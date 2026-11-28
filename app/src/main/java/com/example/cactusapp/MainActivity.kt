package com.example.cactusapp

import android.os.Bundle
import androidx.activity.ComponentActivity
import androidx.activity.compose.setContent
import androidx.compose.foundation.layout.*
import androidx.compose.material3.*
import androidx.compose.runtime.*
import androidx.compose.ui.Modifier
import androidx.compose.ui.unit.dp
import kotlinx.coroutines.Dispatchers
import kotlinx.coroutines.withContext

class MainActivity : ComponentActivity() {
    override fun onCreate(savedInstanceState: Bundle?) {
        super.onCreate(savedInstanceState)
        
        // Cargar modelo desde assets
        val modelBytes = assets.open("needle3.cact").readBytes()
        CactusBridge.nativeLoadModel(modelBytes)
        CactusBridge.nativeInit("Eres un asistente experto en desarrollo de aplicaciones Android nativas con Kotlin y Jetpack Compose.")
        
        setContent {
            MaterialTheme {
                ChatScreen()
            }
        }
    }
}

@Composable
fun ChatScreen() {
    var inputText by remember { mutableStateOf("") }
    var responseText by remember { mutableStateOf("") }
    var isLoading by remember { mutableStateOf(false) }

    Column(
        modifier = Modifier
            .fillMaxSize()
            .padding(16.dp)
    ) {
        Text(
            text = "Asistente Cactus",
            style = MaterialTheme.typography.headlineMedium
        )
        
        Spacer(modifier = Modifier.height(16.dp))
        
        OutlinedTextField(
            value = inputText,
            onValueChange = { inputText = it },
            label = { Text("Escribe tu pregunta") },
            modifier = Modifier.fillMaxWidth()
        )
        
        Spacer(modifier = Modifier.height(8.dp))
        
        Button(
            onClick = {
                isLoading = true
                kotlinx.coroutines.GlobalScope.launch(Dispatchers.Main) {
                    val response = withContext(Dispatchers.IO) {
                        CactusBridge.nativeComplete(inputText)
                    }
                    responseText = response
                    isLoading = false
                }
            },
            enabled = !isLoading && inputText.isNotBlank()
        ) {
            Text(if (isLoading) "Procesando..." else "Enviar")
        }
        
        Spacer(modifier = Modifier.height(16.dp))
        
        if (responseText.isNotBlank()) {
            Card(modifier = Modifier.fillMaxWidth()) {
                Text(
                    text = responseText,
                    modifier = Modifier.padding(16.dp)
                )
            }
        }
    }
}
