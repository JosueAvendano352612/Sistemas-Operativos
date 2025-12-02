#include <iostream>
#include <chrono>
#include <thread>

// Definir un tipo para representar el tiempo usando la biblioteca chrono
using namespace std::chrono;

// Declarar el contador global
auto start_time = high_resolution_clock::now();

// Función para obtener el tiempo transcurrido desde el inicio
double getElapsedTime() {
    auto current_time = high_resolution_clock::now();
    auto duration = duration_cast<seconds>(current_time - start_time);
    return duration.count();
}

int main() {
    // Iniciar el contador global al inicio del programa

    // Bucle principal
    for (int i = 0; i < 10; ++i) {
        // Realizar alguna tarea en el programa

        // Mostrar el tiempo transcurrido
        std::cout << "Tiempo transcurrido: " << getElapsedTime() << " segundos\n";

        // Dormir durante 1 segundo (puedes ajustar esto según tus necesidades)
        std::this_thread::sleep_for(std::chrono::seconds(1));
    }

    return 0;
}
