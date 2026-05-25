#include <iostream>
#include <vector>
#include <map>
#include <string>
#include <sstream>
#include <chrono>
#include <omp.h>

// Funcion secuencial
void conteo_secuencial(
    const std::vector<std::string>& entradas,
    std::map<std::string, int>& resultado) {

    for (const auto& texto : entradas) {

        std::istringstream iss(texto);
        std::string palabra;

        while (iss >> palabra) {
            resultado[palabra]++;
        }
    }
}

// Funcion map
void map_function(
    const std::string& texto,
    std::map<std::string, int>& frecuencias) {

    std::istringstream iss(texto);
    std::string palabra;

    while (iss >> palabra) {
        frecuencias[palabra]++;
    }
}

// Funcion reduce
void reduce_function(
    const std::vector<std::map<std::string, int>>& mapas,
    std::map<std::string, int>& resultado) {

    for (const auto& mapa : mapas) {

        for (const auto& par : mapa) {
            resultado[par.first] += par.second;
        }
    }
}

int main() {

    // Tamaños de prueba
    std::vector<int> tamanos = {
        100,
        1000,
        10000,
        50000
    };

    for (int n : tamanos) {

        std::vector<std::string> entradas;

        // Generacion de datos
        for (int i = 0; i < n; i++) {

            entradas.push_back(
                "MapReduce procesa grandes volumenes de datos");
        }

        // =========================
        // Metodo secuencial
        // =========================

        std::map<std::string, int> resultado_secuencial;

        auto inicio_secuencial =
            std::chrono::high_resolution_clock::now();

        conteo_secuencial(
            entradas,
            resultado_secuencial);

        auto fin_secuencial =
            std::chrono::high_resolution_clock::now();

        auto tiempo_secuencial =
            std::chrono::duration_cast<
            std::chrono::milliseconds>(
            fin_secuencial - inicio_secuencial);

        // =========================
        // Metodo MapReduce
        // =========================

        std::vector<std::map<std::string, int>>
            mapas(entradas.size());

        std::map<std::string, int> resultado_mapreduce;

        auto inicio_mapreduce =
            std::chrono::high_resolution_clock::now();

        // Paralelizacion OpenMP
        #pragma omp parallel for
        for (int i = 0; i < entradas.size(); i++) {

            map_function(
                entradas[i],
                mapas[i]);
        }

        reduce_function(
            mapas,
            resultado_mapreduce);

        auto fin_mapreduce =
            std::chrono::high_resolution_clock::now();

        auto tiempo_mapreduce =
            std::chrono::duration_cast<
            std::chrono::milliseconds>(
            fin_mapreduce - inicio_mapreduce);

        // =========================
        // Resultados
        // =========================

        std::cout << "===================================="
                  << std::endl;

        std::cout << "Cantidad de textos: "
                  << n << std::endl;

        std::cout << "Tiempo secuencial: "
                  << tiempo_secuencial.count()
                  << " ms" << std::endl;

        std::cout << "Tiempo MapReduce: "
                  << tiempo_mapreduce.count()
                  << " ms" << std::endl;
    }

    return 0;
}