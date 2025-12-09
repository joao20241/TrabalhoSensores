#ifndef SISTEMA_SENSOR_H
#define SISTEMA_SENSOR_H

#include <vector>
#include <string>
#include <iostream>

struct Leitura {
    long timestamp;
    float temperatura;

    bool operator<(const Leitura& outra) const { return temperatura < outra.temperatura; }
    bool operator>(const Leitura& outra) const { return temperatura > outra.temperatura; }
    bool operator==(const Leitura& outra) const { return temperatura == outra.temperatura; }
};

class SistemaSensor {
public:
    virtual ~SistemaSensor() {}

    // Métodos fundamentais
    virtual void insert(Leitura leitura) = 0;
    virtual void remove(float temperatura) = 0; // Faltava este
    virtual void printSorted() = 0;
    virtual std::string getNomeEstrategia() = 0;

    // Métodos de análise (Faltavam estes)
    virtual std::vector<Leitura> getMin(int k) = 0;
    virtual std::vector<Leitura> getMax(int k) = 0;
    virtual std::vector<Leitura> rangeQuery(float min, float max) = 0;
    virtual float median() = 0;
};

#endif