#include <jni.h>
#include <android/log.h>
#include <string>
#include "include/cactus.h"

#define LOGI(...) __android_log_print(ANDROID_LOG_INFO, "CactusJNI", __VA_ARGS__)
#define LOGE(...) __android_log_print(ANDROID_LOG_ERROR, "CactusJNI", __VA_ARGS__)

// Definición de herramientas para el agente (formato JSON)
static const char* TOOLS_JSON = R"json([
  {
    "name": "generar_ui_compose",
    "description": "Genera un snippet de código Jetpack Compose UI basado en una descripción.",
    "parameters": {
      "type": "object",
      "properties": {
        "descripcion": {
          "type": "string",
          "description": "Descripción detallada del componente UI a generar."
        }
      },
      "required": ["descripcion"]
    }
  }
])json";

extern "C" {

JNIEXPORT jint JNICALL
Java_com_example_cactusapp_CactusBridge_nativeLoadModel(JNIEnv* env, jclass clazz, jbyteArray modelBytes) {
    jbyte* bytes = env->GetByteArrayElements(modelBytes, nullptr);
    jsize length = env->GetArrayLength(modelBytes);
    
    int result = cactus_load(reinterpret_cast<const unsigned char*>(bytes), length);
    
    env->ReleaseByteArrayElements(modelBytes, bytes, JNI_ABORT);
    
    if (result != 0) {
        LOGE("cactus_load failed: %s", cactus_last_error());
        return -1;
    }
    
    LOGI("Model loaded successfully");
    return 0;
}

JNIEXPORT jint JNICALL
Java_com_example_cactusapp_CactusBridge_nativeInit(JNIEnv* env, jclass clazz, jstring systemPrompt) {
    const char* prompt = env->GetStringUTFChars(systemPrompt, nullptr);
    
    // Pasamos el JSON de herramientas en lugar de nullptr
    int result = cactus_init(prompt, TOOLS_JSON, nullptr);
    
    env->ReleaseStringUTFChars(systemPrompt, prompt);
    
    if (result != 0) {
        LOGE("cactus_init failed: %s", cactus_last_error());
        return -1;
    }
    
    LOGI("Model initialized with tools");
    return 0;
}

JNIEXPORT jstring JNICALL
Java_com_example_cactusapp_CactusBridge_nativeComplete(JNIEnv* env, jclass clazz, jstring input) {
    const char* inputStr = env->GetStringUTFChars(input, nullptr);
    
    char output[4096];
    int result = cactus_complete(inputStr, nullptr, 0, 512, output, sizeof(output));
    
    env->ReleaseStringUTFChars(input, inputStr);
    
    if (result < 0) {
        LOGE("cactus_complete failed: %s", cactus_last_error());
        return env->NewStringUTF("");
    }
    
    return env->NewStringUTF(output);
}

}
