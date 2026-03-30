#include <Arduino.h>
#include <freertos/FreeRTOS.h>
#include <freertos/task.h>
#include <freertos/semphr.h>

// Definición del pin del LED
const int LED_PIN = 2;

// Declaración de los semáforos
SemaphoreHandle_t semaforoLED;

// Prototipos de las tareas
void tareaEncenderLED(void *parameter);
void tareaApagarLED(void *parameter);

void setup() {
  Serial.begin(115200);
  delay(1000);
  
  Serial.println("\n=== Ejercicio Practico 2 - Sincronización con Semáforos ===\n");
  
  // Configurar el pin del LED
  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, LOW);  // LED apagado al inicio
  
  // Crear el semáforo binario (inicialmente vacío, disponible = 0)
  semaforoLED = xSemaphoreCreateBinary();
  
  if (semaforoLED == NULL) {
    Serial.println("Error: No se pudo crear el semáforo");
    while (1) { delay(1000); }  // Detener ejecución
  }
  
  // Crear la tarea que ENCIENDE el LED
  xTaskCreate(
    tareaEncenderLED,   // Función de la tarea
    "Encender LED",     // Nombre de la tarea
    2000,               // Tamaño de la pila (bytes)
    NULL,               // Parámetro
    1,                  // Prioridad
    NULL                // Handle
  );
  
  // Crear la tarea que APAGA el LED
  xTaskCreate(
    tareaApagarLED,     // Función de la tarea
    "Apagar LED",       // Nombre de la tarea
    2000,               // Tamaño de la pila (bytes)
    NULL,               // Parámetro
    1,                  // Prioridad (misma prioridad)
    NULL                // Handle
  );
  
  Serial.println("Tareas creadas. LED controlado con semáforo.\n");
}

void loop() {
  // El loop() queda vacío porque todo se gestiona con tareas
  // Pequeño delay para no saturar el procesador
  delay(100);
}

// ==================================================
// Tarea que ENCIENDE el LED
// ==================================================
void tareaEncenderLED(void *parameter) {
  for (;;) {
    // Esperar 2 segundos antes de encender el LED
    vTaskDelay(1000 / portTICK_PERIOD_MS);
    
    // Encender LED
    digitalWrite(LED_PIN, HIGH);
    Serial.println("[Tarea Encender] LED ENCENDIDO");
    vTaskDelay(1000 / portTICK_PERIOD_MS);

    // Liberar el semáforo para que la tarea de apagar pueda ejecutarse
    xSemaphoreGive(semaforoLED);
    Serial.println("[Tarea Encender] Semáforo liberado");
  }
}

// ==================================================
// Tarea que APAGA el LED
// ==================================================
void tareaApagarLED(void *parameter) {
  for (;;) {
    // Esperar a que el semáforo esté disponible (lo libera la tarea de encender)
    if (xSemaphoreTake(semaforoLED, portMAX_DELAY) == pdTRUE) {
      // Apagar LED
      digitalWrite(LED_PIN, LOW);
      Serial.println("[Tarea Apagar] LED APAGADO");
      
      // Pequeña pausa antes de volver a esperar el semáforo
      vTaskDelay(100 / portTICK_PERIOD_MS);
    }
  }
}