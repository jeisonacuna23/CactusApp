package com.example.cactusapp

object CactusBridge {
    external fun nativeLoadModel(modelBytes: ByteArray): Int
    external fun nativeInit(systemPrompt: String): Int
    external fun nativeComplete(input: String): String

    init {
        System.loadLibrary("cactus_jni")
    }
}
