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
    .version = "0.56.5",
    .description = "Clever Audio Plugin wrapper for the Skred engine",
    .features = (const char*[]){CLAP_PLUGIN_FEATURE_INSTRUMENT, CLAP_PLUGIN_FEATURE_SYNTHESIZER, NULL}
};

typedef struct {
    clap_plugin_t plugin;
    const clap_host_t* host;
    float sample_rate;
} pulp_plugin_t;

static bool pulp_init(const struct clap_plugin *plugin) {
    pulp_plugin_t *self = (pulp_plugin_t*)plugin->plugin_data;
    return true;
}

static void pulp_destroy(const struct clap_plugin *plugin) {
    pulp_plugin_t *self = (pulp_plugin_t*)plugin->plugin_data;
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
                skred_poly_note(0, note->key, (float)note->key, note->velocity, 0.0f);
            } else if (ev->type == CLAP_EVENT_NOTE_OFF) {
                const clap_event_note_t *note = (const clap_event_note_t*)ev;
                skred_poly_release(0, note->key, note->velocity);
            }
        }
    }

    // 2. Render Audio
    if (process->audio_outputs_count > 0 && process->audio_outputs[0].channel_count == 2) {
        float *out_l = process->audio_outputs[0].data32[0];
        float *out_r = process->audio_outputs[0].data32[1];
        skred_process_stereo(out_l, out_r, process->frames_count);
    }
    
    return CLAP_PROCESS_CONTINUE;
}

static const void* pulp_get_extension(const struct clap_plugin *plugin, const char *id) {
    return NULL;
}

static void pulp_on_main_thread(const struct clap_plugin *plugin) {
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
