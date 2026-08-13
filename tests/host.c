#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dlfcn.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>
#include <pthread.h>

#define MINIAUDIO_IMPLEMENTATION
#include "miniaudio.h"

#include <clap/clap.h>

// Simple event queue for the audio thread
typedef struct {
    clap_event_note_t note_on;
    bool pending;
} audio_event_t;

static const clap_plugin_t *g_plugin = NULL;
static audio_event_t g_pending_event = {0};

static uint32_t my_events_size(const struct clap_input_events *list) {
    return g_pending_event.pending ? 1 : 0;
}

static const clap_event_header_t* my_events_get(const struct clap_input_events *list, uint32_t index) {
    if (index == 0 && g_pending_event.pending) {
        return (const clap_event_header_t*)&g_pending_event.note_on;
    }
    return NULL;
}

static void data_callback(ma_device* pDevice, void* pOutput, const void* pInput, ma_uint32 frameCount) {
    if (!g_plugin) return;

    clap_input_events_t in_events = { .size = my_events_size, .get = my_events_get };
    clap_output_events_t out_events = {0};
    
    clap_audio_buffer_t out_buffer = {0};
    out_buffer.channel_count = 2;
    out_buffer.latency = 0;
    out_buffer.constant_mask = 0;
    
    clap_audio_buffer_t in_buffer = {0};
    in_buffer.channel_count = 2;
    in_buffer.latency = 0;
    in_buffer.constant_mask = 0;
    
    float buf_l[4096];
    float buf_r[4096];
    float in_buf_l[4096];
    float in_buf_r[4096];
    
    float *out_channels[2] = { buf_l, buf_r };
    out_buffer.data32 = out_channels;
    
    float *in_channels[2] = { in_buf_l, in_buf_r };
    in_buffer.data32 = in_channels;
    
    if (pInput) {
        const float *in_interleaved = (const float*)pInput;
        for (ma_uint32 i = 0; i < frameCount; i++) {
            in_buf_l[i] = in_interleaved[i*2];
            in_buf_r[i] = in_interleaved[i*2+1];
        }
    } else {
        memset(in_buf_l, 0, sizeof(float) * frameCount);
        memset(in_buf_r, 0, sizeof(float) * frameCount);
    }

    clap_process_t process = {
        .steady_time = 0,
        .frames_count = frameCount,
        .transport = NULL,
        .audio_inputs = &in_buffer,
        .audio_inputs_count = 1,
        .audio_outputs = &out_buffer,
        .audio_outputs_count = 1,
        .in_events = &in_events,
        .out_events = &out_events
    };

    g_plugin->process(g_plugin, &process);
    
    g_pending_event.pending = false; // consume event

    // Interleave
    float *out = (float*)pOutput;
    for (ma_uint32 i = 0; i < frameCount; i++) {
        out[i*2] = buf_l[i];
        out[i*2+1] = buf_r[i];
    }
}

// Terminal utilities for non-blocking raw input
void set_terminal_raw() {
    struct termios term;
    tcgetattr(STDIN_FILENO, &term);
    term.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &term);
    int flags = fcntl(STDIN_FILENO, F_GETFL, 0);
    fcntl(STDIN_FILENO, F_SETFL, flags | O_NONBLOCK);
}

void reset_terminal() {
    struct termios term;
    tcgetattr(STDIN_FILENO, &term);
    term.c_lflag |= (ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &term);
    int flags = fcntl(STDIN_FILENO, F_GETFL, 0);
    fcntl(STDIN_FILENO, F_SETFL, flags & ~O_NONBLOCK);
}

static const void* host_get_extension(const clap_host_t *host, const char *extension_id) { return NULL; }
static void host_request_restart(const clap_host_t *host) {}
static void host_request_process(const clap_host_t *host) {}
static void host_request_callback(const clap_host_t *host) {}

static clap_host_t g_host = {
    .clap_version = CLAP_VERSION_INIT,
    .name = "PulpTestHost",
    .vendor = "octetta",
    .url = "",
    .version = "0.1.0",
    .host_data = NULL,
    .get_extension = host_get_extension,
    .request_restart = host_request_restart,
    .request_process = host_request_process,
    .request_callback = host_request_callback
};

int main(int argc, char **argv) {
    if (argc < 2) {
        printf("Usage: %s <path_to_plugin.clap> [optional_skred_patch.txt]\n", argv[0]);
        return 1;
    }

    const char *plugin_path = argv[1];
    void *handle = dlopen(plugin_path, RTLD_NOW | RTLD_LOCAL);
    if (!handle) {
        printf("Failed to load plugin: %s\n", dlerror());
        return 1;
    }

    const clap_plugin_entry_t *entry = (const clap_plugin_entry_t *)dlsym(handle, "clap_entry");
    if (!entry || !entry->init(plugin_path)) {
        printf("Failed to init CLAP entry!\n");
        return 1;
    }

    const clap_plugin_factory_t *factory = (const clap_plugin_factory_t *)entry->get_factory(CLAP_PLUGIN_FACTORY_ID);
    const clap_plugin_descriptor_t *desc = factory->get_plugin_descriptor(factory, 0);
    
    g_plugin = factory->create_plugin(factory, &g_host, desc->id);
    if (!g_plugin) {
        printf("Failed to create plugin!\n");
        return 1;
    }

    g_plugin->init(g_plugin);

    ma_device_config config = ma_device_config_init(ma_device_type_duplex);
    config.playback.format   = ma_format_f32;
    config.playback.channels = 2;
    config.capture.format    = ma_format_f32;
    config.capture.channels  = 2;
    config.sampleRate        = 44100;
    config.dataCallback      = data_callback;

    ma_device device;
    if (ma_device_init(NULL, &config, &device) != MA_SUCCESS) {
        printf("Failed to init audio device.\n");
        return 1;
    }

    g_plugin->activate(g_plugin, config.sampleRate, 16, 4096);
    
    // Set up a default voice patch so it's not silent!
    const clap_plugin_state_t *state_ext = (const clap_plugin_state_t *)g_plugin->get_extension(g_plugin, CLAP_EXT_STATE);
    if (state_ext) {
        char *file_patch = NULL;
        const char *patch_to_load = "w=saw o1.w=saw a=0.01 d=0.1 s=0.8 r=0.5 f.f=0.5 f.r=0.1 v=0.5";
        
        if (argc >= 3) {
            FILE *f = fopen(argv[2], "r");
            if (f) {
                fseek(f, 0, SEEK_END);
                long fsize = ftell(f);
                fseek(f, 0, SEEK_SET);
                file_patch = malloc(fsize + 1);
                fread(file_patch, fsize, 1, f);
                fclose(f);
                file_patch[fsize] = '\0';
                patch_to_load = file_patch;
            } else {
                printf("Failed to open patch file %s, using default.\n", argv[2]);
            }
        }
        
        struct my_stream {
            clap_istream_t stream;
            const char *data;
            int64_t pos;
            int64_t len;
        } patch_stream;
        
        patch_stream.data = patch_to_load;
        patch_stream.pos = 0;
        patch_stream.len = strlen(patch_to_load);
        
        int64_t stream_read(const struct clap_istream *stream, void *buffer, uint64_t size) {
            struct my_stream *s = (struct my_stream *)stream;
            int64_t avail = s->len - s->pos;
            if (avail <= 0) return 0;
            int64_t to_read = (size < avail) ? size : avail;
            memcpy(buffer, s->data + s->pos, to_read);
            s->pos += to_read;
            return to_read;
        }
        
        patch_stream.stream.read = stream_read;
        state_ext->load(g_plugin, &patch_stream.stream);
        if (file_patch) {
            printf("Loaded patch from %s:\n%s\n", argv[2], patch_to_load);
            free(file_patch);
        } else {
            printf("Loaded default patch: %s\n", patch_to_load);
        }
    }

    g_plugin->start_processing(g_plugin);
    ma_device_start(&device);

    printf("\n>>> Realtime CLAP Host Running! <<<\n");
    printf("Playing %s by %s\n\n", desc->name, desc->vendor);
    printf("Controls:\n");
    printf("  [a] [w] [s] [e] [d] [f] [t] [g] [y] [h] [u] [j] [k] - Play Notes\n");
    printf("  [z] - Send ALL NOTES OFF\n");
    printf("  [q] - Quit\n\n");

    set_terminal_raw();

    char c;
    while (1) {
        if (read(STDIN_FILENO, &c, 1) > 0) {
            if (c == 'q') break;
            
            int note = -1;
            switch(c) {
                case 'a': note = 60; break;
                case 'w': note = 61; break;
                case 's': note = 62; break;
                case 'e': note = 63; break;
                case 'd': note = 64; break;
                case 'f': note = 65; break;
                case 't': note = 66; break;
                case 'g': note = 67; break;
                case 'y': note = 68; break;
                case 'h': note = 69; break;
                case 'u': note = 70; break;
                case 'j': note = 71; break;
                case 'k': note = 72; break;
            }
            
            if (note != -1) {
                printf("\r[DEBUG] Sending NOTE ON: %d\n", note);
                g_pending_event.note_on.header.size = sizeof(clap_event_note_t);
                g_pending_event.note_on.header.time = 0;
                g_pending_event.note_on.header.space_id = CLAP_CORE_EVENT_SPACE_ID;
                g_pending_event.note_on.header.type = CLAP_EVENT_NOTE_ON;
                g_pending_event.note_on.header.flags = 0;
                g_pending_event.note_on.port_index = 0;
                g_pending_event.note_on.key = note;
                g_pending_event.note_on.channel = 0;
                g_pending_event.note_on.velocity = 1.0;
                g_pending_event.pending = true;
            } else if (c == 'z') {
                printf("\r[DEBUG] Sending NOTE OFF (panic)\n");
                g_pending_event.note_on.header.size = sizeof(clap_event_note_t);
                g_pending_event.note_on.header.time = 0;
                g_pending_event.note_on.header.space_id = CLAP_CORE_EVENT_SPACE_ID;
                g_pending_event.note_on.header.type = CLAP_EVENT_NOTE_OFF;
                g_pending_event.note_on.header.flags = 0;
                g_pending_event.note_on.port_index = 0;
                g_pending_event.note_on.key = 60; 
                g_pending_event.note_on.velocity = 0.0;
                g_pending_event.pending = true;
            }
        }
        usleep(5000); // sleep 5ms
    }

    reset_terminal();

    ma_device_uninit(&device);
    g_plugin->stop_processing(g_plugin);
    g_plugin->deactivate(g_plugin);
    g_plugin->destroy(g_plugin);
    entry->deinit();
    dlclose(handle);

    return 0;
}
