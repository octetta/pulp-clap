#include <stdio.h>
#include <stdlib.h>
#include <dlfcn.h>
#include <clap/clap.h>

int main(int argc, char **argv) {
    if (argc < 2) {
        printf("Usage: %s <path_to_plugin.clap>\n", argv[0]);
        return 1;
    }

    const char *plugin_path = argv[1];
    printf("Loading CLAP plugin: %s\n", plugin_path);

    void *handle = dlopen(plugin_path, RTLD_NOW | RTLD_LOCAL);
    if (!handle) {
        printf("Failed to load plugin: %s\n", dlerror());
        return 1;
    }

    const clap_plugin_entry_t *entry = (const clap_plugin_entry_t *)dlsym(handle, "clap_entry");
    if (!entry) {
        printf("Failed to find clap_entry symbol!\n");
        return 1;
    }

    printf("Found clap_entry! Init-ing plugin...\n");
    if (!entry->init(plugin_path)) {
        printf("entry->init() failed!\n");
        return 1;
    }

    const clap_plugin_factory_t *factory = (const clap_plugin_factory_t *)entry->get_factory(CLAP_PLUGIN_FACTORY_ID);
    if (!factory) {
        printf("Failed to get plugin factory!\n");
        return 1;
    }

    uint32_t count = factory->get_plugin_count(factory);
    printf("Plugin contains %u instruments.\n", count);

    for (uint32_t i = 0; i < count; i++) {
        const clap_plugin_descriptor_t *desc = factory->get_plugin_descriptor(factory, i);
        printf("\n--- Plugin %u ---\n", i);
        printf("ID: %s\n", desc->id);
        printf("Name: %s\n", desc->name);
        printf("Vendor: %s\n", desc->vendor);
        printf("Version: %s\n", desc->version);
        printf("Description: %s\n", desc->description);
    }

    entry->deinit();
    dlclose(handle);

    printf("\nSuccess! The plugin is a valid CLAP binary.\n");
    return 0;
}
