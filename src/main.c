#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <cjson/cJSON.h>

const char* sample_json = "{"
    "\"name\": \"Sample Project\","
    "\"version\": \"1.0.0\","
    "\"features\": ["
        "\"JSON parsing\","
        "\"Meson build system\","
        "\"Conan package management\""
    "]"
"}";

void print_json_info(const char* json_string) {
    cJSON *json = cJSON_Parse(json_string);
    if (json == NULL) {
        const char *error_ptr = cJSON_GetErrorPtr();
        if (error_ptr != NULL) {
            fprintf(stderr, "Error parsing JSON: %s\n", error_ptr);
        }
        return;
    }

    cJSON *name = cJSON_GetObjectItemCaseSensitive(json, "name");
    cJSON *version = cJSON_GetObjectItemCaseSensitive(json, "version");
    cJSON *features = cJSON_GetObjectItemCaseSensitive(json, "features");

    if (cJSON_IsString(name) && (name->valuestring != NULL)) {
        printf("Project Name: %s\n", name->valuestring);
    }

    if (cJSON_IsString(version) && (version->valuestring != NULL)) {
        printf("Version: %s\n", version->valuestring);
    }

    if (cJSON_IsArray(features)) {
        printf("Features:\n");
        cJSON *feature = NULL;
        cJSON_ArrayForEach(feature, features) {
            if (cJSON_IsString(feature) && (feature->valuestring != NULL)) {
                printf("  - %s\n", feature->valuestring);
            }
        }
    }

    cJSON_Delete(json);
}

int main(void) {
    printf("=== C Development Sample with Meson and Conan ===\n\n");
    
    print_json_info(sample_json);
    
    printf("\nBuild system: Meson\n");
    printf("Package manager: Conan\n");
    printf("JSON library: cJSON\n");
    
    return 0;
}