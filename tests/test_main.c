#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>
#include <cjson/cJSON.h>

int test_json_parsing() {
    const char* test_json = "{\"test\": \"value\", \"number\": 42}";
    
    cJSON *json = cJSON_Parse(test_json);
    if (json == NULL) {
        printf("FAIL: JSON parsing failed\n");
        return 1;
    }
    
    cJSON *test_item = cJSON_GetObjectItemCaseSensitive(json, "test");
    if (!cJSON_IsString(test_item) || strcmp(test_item->valuestring, "value") != 0) {
        printf("FAIL: String value incorrect\n");
        cJSON_Delete(json);
        return 1;
    }
    
    cJSON *number_item = cJSON_GetObjectItemCaseSensitive(json, "number");
    if (!cJSON_IsNumber(number_item) || number_item->valueint != 42) {
        printf("FAIL: Number value incorrect\n");
        cJSON_Delete(json);
        return 1;
    }
    
    cJSON_Delete(json);
    printf("PASS: JSON parsing test\n");
    return 0;
}

int test_json_array() {
    const char* array_json = "{\"items\": [\"first\", \"second\", \"third\"]}";
    
    cJSON *json = cJSON_Parse(array_json);
    if (json == NULL) {
        printf("FAIL: Array JSON parsing failed\n");
        return 1;
    }
    
    cJSON *items = cJSON_GetObjectItemCaseSensitive(json, "items");
    if (!cJSON_IsArray(items)) {
        printf("FAIL: Items is not an array\n");
        cJSON_Delete(json);
        return 1;
    }
    
    int array_size = cJSON_GetArraySize(items);
    if (array_size != 3) {
        printf("FAIL: Array size incorrect, expected 3 got %d\n", array_size);
        cJSON_Delete(json);
        return 1;
    }
    
    cJSON_Delete(json);
    printf("PASS: JSON array test\n");
    return 0;
}

int main() {
    printf("Running tests...\n");
    
    int failures = 0;
    failures += test_json_parsing();
    failures += test_json_array();
    
    if (failures == 0) {
        printf("All tests passed!\n");
        return 0;
    } else {
        printf("%d test(s) failed!\n", failures);
        return 1;
    }
}