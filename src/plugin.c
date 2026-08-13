#include <string.h>
#include <stdlib.h>
#include <stdio.h>

#include <clap/clap.h>
#include <skred/api.h>

static const clap_plugin_descriptor_t s_pulp_descriptor = {
    .clap_version = CLAP_VERSION_INIT,
    .id = "com.octetta.pulp",
    .name = "PULP Skred",
    .vendor = "octetta",
    .url = "https://github.com/octetta/pulp",
    .manual_url = "",
    .support_url = "",
    .version = "0.1.0",
    .description = "Clever Audio Plugin wrapper for the Skred engine",
    .features = (const char*[]){CLAP_PLUGIN_FEATURE_INSTRUMENT, CLAP_PLUGIN_FEATURE_SYNTHESIZER, NULL}
};

typedef struct {
    clap_plugin_t plugin;
    const clap_host_t* host;
    float sample_rate;
    char *script_state; // Stores the loaded Skode script
} pulp_plugin_t;

static bool pulp_init(const struct clap_plugin *plugin) {
    pulp_plugin_t *self = (pulp_plugin_t*)plugin->plugin_data;
    return true;
}

static void pulp_destroy(const struct clap_plugin *plugin) {
    pulp_plugin_t *self = (pulp_plugin_t*)plugin->plugin_data;
    if (self->script_state) free(self->script_state);
    free(self);
}

static bool pulp_activate(const struct clap_plugin *plugin,
                          double sample_rate,
                          uint32_t min_frames_count,
                          uint32_t max_frames_count) {
    pulp_plugin_t *self = (pulp_plugin_t*)plugin->plugin_data;
    self->sample_rate = sample_rate;
    
    // Start skred in headless mode with up to 64 voices
    if (skred_start_headless(64, (int)sample_rate) != 0) {
        return false;
    }
    
    return true;
}

static void pulp_deactivate(const struct clap_plugin *plugin) {
    skred_stop();
}

static bool pulp_start_processing(const struct clap_plugin *plugin) {
    return true;
}

static void pulp_stop_processing(const struct clap_plugin *plugin) {
}

static void pulp_reset(const struct clap_plugin *plugin) {
}

#include <clap/ext/params.h>
#include <skred/skode.h>

// --- Parameters Extension ---

static uint32_t pulp_params_count(const clap_plugin_t *plugin) {
    return 1; // Just one test parameter for now
}

static bool pulp_params_get_info(const clap_plugin_t *plugin, uint32_t param_index, clap_param_info_t *param_info) {
    if (param_index == 0) {
        param_info->id = SKODE_OP_FILTER_FREQ;
        param_info->flags = CLAP_PARAM_IS_AUTOMATABLE | CLAP_PARAM_IS_MODULATABLE;
        param_info->cookie = NULL;
        strncpy(param_info->name, "Filter Cutoff", sizeof(param_info->name));
        strncpy(param_info->module, "Filter", sizeof(param_info->module));
        param_info->min_value = 0.0;
        param_info->max_value = 1.0;
        param_info->default_value = 0.5;
        return true;
    }
    return false;
}

static bool pulp_params_get_value(const clap_plugin_t *plugin, clap_id param_id, double *value) {
    if (param_id == SKODE_OP_FILTER_FREQ) {
        *value = 0.5; // We'd ideally pull this from synth state, but fixed for prototype
        return true;
    }
    return false;
}

static bool pulp_params_value_to_text(const clap_plugin_t *plugin, clap_id param_id, double value, char *display, uint32_t size) {
    snprintf(display, size, "%.2f", value);
    return true;
}

static bool pulp_params_text_to_value(const clap_plugin_t *plugin, clap_id param_id, const char *display, double *value) {
    *value = atof(display);
    return true;
}

static void pulp_params_flush(const clap_plugin_t *plugin, const clap_input_events_t *in, const clap_output_events_t *out) {
    // Process parameter changes when audio is not running
}

static const clap_plugin_params_t s_pulp_params = {
    .count = pulp_params_count,
    .get_info = pulp_params_get_info,
    .get_value = pulp_params_get_value,
    .value_to_text = pulp_params_value_to_text,
    .text_to_value = pulp_params_text_to_value,
    .flush = pulp_params_flush
};

// --- State Extension ---
#include <clap/ext/state.h>

static bool pulp_state_save(const clap_plugin_t *plugin, const clap_ostream_t *stream) {
    pulp_plugin_t *self = (pulp_plugin_t*)plugin->plugin_data;
    if (!self->script_state) return true;
    
    int64_t len = strlen(self->script_state);
    int64_t written = 0;
    while (written < len) {
        int64_t r = stream->write(stream, self->script_state + written, len - written);
        if (r < 0) return false;
        written += r;
    }
    return true;
}

static bool pulp_state_load(const clap_plugin_t *plugin, const clap_istream_t *stream) {
    pulp_plugin_t *self = (pulp_plugin_t*)plugin->plugin_data;
    
    // Read entire stream into a buffer
    size_t capacity = 4096;
    size_t size = 0;
    char *buffer = malloc(capacity);
    if (!buffer) return false;
    
    while (true) {
        if (size >= capacity - 1) {
            capacity *= 2;
            char *new_buf = realloc(buffer, capacity);
            if (!new_buf) {
                free(buffer);
                return false;
            }
            buffer = new_buf;
        }
        int64_t r = stream->read(stream, buffer + size, capacity - size - 1);
        if (r == 0) break; // EOF
        if (r < 0) {
            free(buffer);
            return false;
        }
        size += r;
    }
    
    buffer[size] = '\0';
    
    if (self->script_state) free(self->script_state);
    self->script_state = buffer;
    
    // Execute the loaded script into Skred!
    skred_command(self->script_state);
    
    return true;
}

static const clap_plugin_state_t s_pulp_state = {
    .save = pulp_state_save,
    .load = pulp_state_load
};

static uint32_t pulp_audio_ports_count(const clap_plugin_t *plugin, bool is_input) {
    return 1; // 1 stereo input port, 1 stereo output port
}

static bool pulp_audio_ports_get(const clap_plugin_t *plugin,
                                 uint32_t index,
                                 bool is_input,
                                 clap_audio_port_info_t *info) {
    if (index != 0) return false;
    
    info->id = is_input ? 1 : 0;
    strncpy(info->name, is_input ? "Input" : "Output", sizeof(info->name));
    info->channel_count = 2; // Stereo
    info->flags = CLAP_AUDIO_PORT_IS_MAIN;
    info->port_type = CLAP_PORT_STEREO;
    info->in_place_pair = CLAP_INVALID_ID;
    
    return true;
}

static const clap_plugin_audio_ports_t s_pulp_audio_ports = {
    .count = pulp_audio_ports_count,
    .get = pulp_audio_ports_get
};

static const void* pulp_get_extension(const struct clap_plugin *plugin, const char *id) {
    if (strcmp(id, CLAP_EXT_PARAMS) == 0) {
        return &s_pulp_params;
    }
    if (strcmp(id, CLAP_EXT_STATE) == 0) {
        return &s_pulp_state;
    }
    if (strcmp(id, CLAP_EXT_AUDIO_PORTS) == 0) {
        return &s_pulp_audio_ports;
    }
    return NULL;
}

static void pulp_on_main_thread(const struct clap_plugin *plugin) {
}

static clap_process_status pulp_process(const struct clap_plugin *plugin,
                                        const clap_process_t *process) {
    pulp_plugin_t *self = (pulp_plugin_t*)plugin->plugin_data;
    
    // 1. Handle Events (Note On, Note Off, Parameters)
    const uint32_t ev_count = process->in_events->size(process->in_events);
    for (uint32_t i = 0; i < ev_count; ++i) {
        const clap_event_header_t *ev = process->in_events->get(process->in_events, i);
        if (ev->space_id == CLAP_CORE_EVENT_SPACE_ID) {
            if (ev->type == CLAP_EVENT_NOTE_ON) {
                const clap_event_note_t *note = (const clap_event_note_t*)ev;
                // Direct Mono routing to Voice 0
                double val[1];
                val[0] = note->key;
                skred_execute_opcode(0, SKODE_OP_MIDI_NOTE, 1, val);
                val[0] = note->velocity;
                skred_execute_opcode(0, SKODE_OP_VELOCITY, 1, val);
            } else if (ev->type == CLAP_EVENT_NOTE_OFF) {
                const clap_event_note_t *note = (const clap_event_note_t*)ev;
                double val[1];
                val[0] = 0.0;
                skred_execute_opcode(0, SKODE_OP_VELOCITY, 1, val);
            } else if (ev->type == CLAP_EVENT_PARAM_VALUE) {
                const clap_event_param_value_t *param = (const clap_event_param_value_t*)ev;
                
                // --- THE FAST PATH ---
                // param->param_id is exactly our skode_opcode_t!
                double args[1] = { param->value };
                skred_execute_opcode(-1, param->param_id, 1, args); // -1 voice applies to currently active voice, or we can iterate
            }
        }
    }

    // 2. Render Audio
    if (process->audio_outputs_count > 0 && process->audio_outputs[0].channel_count == 2) {
        float *out_l = process->audio_outputs[0].data32[0];
        float *out_r = process->audio_outputs[0].data32[1];
        
        const float *in_l = NULL;
        const float *in_r = NULL;
        if (process->audio_inputs_count > 0 && process->audio_inputs[0].channel_count == 2) {
            in_l = process->audio_inputs[0].data32[0];
            in_r = process->audio_inputs[0].data32[1];
        }
        
        skred_process_stereo_with_input(out_l, out_r, in_l, in_r, process->frames_count);
    }
    
    return CLAP_PROCESS_CONTINUE;
}

static const clap_plugin_t* pulp_create_plugin(const clap_plugin_factory_t *factory,
                                               const clap_host_t *host,
                                               const char *plugin_id) {
    if (strcmp(plugin_id, s_pulp_descriptor.id) != 0) {
        return NULL;
    }

    pulp_plugin_t *self = (pulp_plugin_t*)calloc(1, sizeof(pulp_plugin_t));
    if (!self) return NULL;

    self->host = host;
    self->plugin.desc = &s_pulp_descriptor;
    self->plugin.plugin_data = self;
    
    self->plugin.init = pulp_init;
    self->plugin.destroy = pulp_destroy;
    self->plugin.activate = pulp_activate;
    self->plugin.deactivate = pulp_deactivate;
    self->plugin.start_processing = pulp_start_processing;
    self->plugin.stop_processing = pulp_stop_processing;
    self->plugin.reset = pulp_reset;
    self->plugin.process = pulp_process;
    self->plugin.get_extension = pulp_get_extension;
    self->plugin.on_main_thread = pulp_on_main_thread;

    return &self->plugin;
}

static uint32_t pulp_get_plugin_count(const clap_plugin_factory_t *factory) {
    return 1;
}

static const clap_plugin_descriptor_t* pulp_get_plugin_descriptor(const clap_plugin_factory_t *factory, uint32_t index) {
    if (index == 0) return &s_pulp_descriptor;
    return NULL;
}

static const clap_plugin_factory_t s_pulp_factory = {
    .get_plugin_count = pulp_get_plugin_count,
    .get_plugin_descriptor = pulp_get_plugin_descriptor,
    .create_plugin = pulp_create_plugin,
};

CLAP_EXPORT const void* clap_entry_get_factory(const char *factory_id) {
    if (strcmp(factory_id, CLAP_PLUGIN_FACTORY_ID) == 0) {
        return &s_pulp_factory;
    }
    return NULL;
}

static bool clap_entry_init(const char *plugin_path) {
    return true;
}

static void clap_entry_deinit(void) {
}

CLAP_EXPORT const clap_plugin_entry_t clap_entry = {
    .clap_version = CLAP_VERSION_INIT,
    .init = clap_entry_init,
    .deinit = clap_entry_deinit,
    .get_factory = clap_entry_get_factory,
};
