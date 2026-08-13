#include <stdio.h>
#include <skred/skode.h>

int main() {
    printf("## Available CLAP Parameters\n\n");
    printf("| Param ID | Opcode Value | Name / Description |\n");
    printf("| :--- | :---: | :--- |\n");

    for (int i = 1; i < 256; i++) { // Skip SKODE_OP_NONE (0)
        skode_opcode_t op = (skode_opcode_t)i;
        if (skode_opcode_supported(op)) {
            const char *name = skode_opcode_name((uint8_t)i);
            if (name) {
                printf("| `SKODE_OP_%s` | `%d` | *Internal engine mapping for %s* |\n", 
                       name, i, name);
            }
        }
    }
    
    printf("\n*This table is auto-generated directly from the Skred engine's internal opcode dictionary.*\n");
    return 0;
}
