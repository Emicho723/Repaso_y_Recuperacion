#include <iostream>
#include <string>
#include <cstdlib>
#include <ctime>
using namespace std;

char simbolos[4] = {'@', '#', '$', '%'};

class Jugador {
private:
    string nombre;
    int monedas;
public:
    Jugador(string n, int m) {
        nombre = n;
        monedas = m;
    }
    int getMonedas() {
        return monedas;
    }
    string getNombre() {
        return nombre;
    }
    bool apostar(int cantidad) {
        if (cantidad > monedas) return false;
        monedas -= cantidad;
        return true;
    }
    void ganar(int premio) {
        monedas += premio;
    }
    void mostrarSaldo() {
        cout << nombre << " | Monedas: " << monedas << endl;
    }
};

class Maquina {
private:
    char r1, r2, r3;
public:
    Maquina() {
        r1 = ' '; r2 = ' '; r3 = ' ';
    }
    void tirar() {
        r1 = simbolos[rand() % 4];
        r2 = simbolos[rand() % 4];
        r3 = simbolos[rand() % 4];
    }
    void mostrarResultado() {
        cout << "[ " << r1 << " ] [ " << r2 << " ] [ " << r3 << " ]" << endl;
    }
    int calcularPremio() {
        if (r1 == r2 && r2 == r3) return 50;
        if (r1 == r2 || r2 == r3 || r1 == r3) return 20;
        return 0;
    }
};

int main() {
    srand(time(0));

    string nombre;
    cout << "=== TRAGAMONEDAS ===" << endl;
    cout << "Tu nombre: ";
    cin >> nombre;

    Jugador jugador(nombre, 100);
    Maquina maquina;

    bool jugando = true;

    while (jugando) {
        cout << "\n--------------------" << endl;
        jugador.mostrarSaldo();

        if (jugador.getMonedas() < 10) {
            cout << "No tienes monedas suficientes para jugar. Fin del juego." << endl;
            break;
        }

        char opcion;
        cout << "Tirar? (s/n): ";
        cin >> opcion;
        while (opcion != 's' && opcion != 'n') {
            cout << "Opcion invalida. Ingresa s o n: ";
            cin >> opcion;
        }

        if (opcion == 'n') {
            jugando = false;
        } else {
            jugador.apostar(10);
            maquina.tirar();
            maquina.mostrarResultado();

            int premio = maquina.calcularPremio();
            if (premio == 50) {
                cout << "3 iguales! Ganas 50 monedas!" << endl;
                jugador.ganar(50);
            } else if (premio == 20) {
                cout << "2 iguales! Ganas 20 monedas." << endl;
                jugador.ganar(20);
            } else {
                cout << "Sin suerte esta vez." << endl;
            }
        }
    }

    cout << "\n--- Fin del juego ---" << endl;
    jugador.mostrarSaldo();
    return 0;
}