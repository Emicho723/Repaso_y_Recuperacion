#include <iostream>
#include <string>
#include <cstdlib>
#include <ctime>
using namespace std;

int mazo[13] = {2, 3, 4, 5, 6, 7, 8, 9, 10, 10, 10, 10, 11};

class Jugador {
private:
    string nombre;
    int puntos;
public:
    Jugador(string n, int p) {
        nombre = n;
        puntos = p;
    }
    string getNombre() {
        return nombre;
    }
    int getPuntos() {
        return puntos;
    }
    void sumarPuntos(int carta) {
        puntos += carta;
    }
    void mostrar() {
        cout << nombre << " tiene: " << puntos << " puntos" << endl;
    }
};

class Mazo {
private:
    int cartas[13];
    int cantidad;
public:
    Mazo() {
        cantidad = 13;
        for (int i = 0; i < 13; i++)
            cartas[i] = mazo[i];
    }
    int sacarCarta() {
        return cartas[rand() % cantidad];
    }
};

int main() {
    srand(time(0));

    string nombre;
    cout << "=== BLACKJACK ===" << endl;
    cout << "Tu nombre: ";
    cin >> nombre;

    bool seguirJugando = true;

    while (seguirJugando) {
        Jugador jugador(nombre, 0);
        Jugador dealer("Dealer", 0);
        Mazo m;

        int c1 = m.sacarCarta();
        int c2 = m.sacarCarta();
        jugador.sumarPuntos(c1);
        jugador.sumarPuntos(c2);

        cout << "\n--- Nueva ronda ---" << endl;
        cout << "Tus cartas iniciales: " << c1 << " y " << c2 << endl;
        jugador.mostrar();

        if (jugador.getPuntos() == 21) {
            cout << "Blackjack! Ganas!" << endl;
        } else {
            bool turnoActivo = true;
            while (turnoActivo && jugador.getPuntos() < 21) {
                char opcion;
                cout << "Pedir carta (p) o plantarse (s): ";
                cin >> opcion;
                while (opcion != 'p' && opcion != 's') {
                    cout << "Opcion invalida. Ingresa p o s: ";
                    cin >> opcion;
                }
                if (opcion == 'p') {
                    int nueva = m.sacarCarta();
                    jugador.sumarPuntos(nueva);
                    cout << "Nueva carta: " << nueva << endl;
                    jugador.mostrar();
                    if (jugador.getPuntos() > 21) {
                        cout << "Te pasaste de 21. Perdiste!" << endl;
                        turnoActivo = false;
                    }
                } else {
                    turnoActivo = false;
                }
            }

            if (jugador.getPuntos() <= 21) {
                int dc1 = m.sacarCarta();
                int dc2 = m.sacarCarta();
                dealer.sumarPuntos(dc1);
                dealer.sumarPuntos(dc2);
                cout << "\nDealer destapa: " << dc1 << " y " << dc2 << endl;
                while (dealer.getPuntos() < 17) {
                    int dc = m.sacarCarta();
                    dealer.sumarPuntos(dc);
                    cout << "Dealer pide: " << dc << endl;
                }
                dealer.mostrar();

                if (dealer.getPuntos() > 21 || jugador.getPuntos() > dealer.getPuntos())
                    cout << "Ganaste!" << endl;
                else if (jugador.getPuntos() == dealer.getPuntos())
                    cout << "Empate!" << endl;
                else
                    cout << "Gano el dealer." << endl;
            }
        }

        char otra;
        cout << "\nJugar otra ronda? (s/n): ";
        cin >> otra;
        if (otra != 's') seguirJugando = false;
    }
    return 0;
}