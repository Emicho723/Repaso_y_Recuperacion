#include <iostream>
#include <string>
#include <cstdlib>
#include <ctime>
using namespace std;

char tablero[9] = {' ',' ',' ',' ',' ',' ',' ',' ',' '};

void mostrarTablero() {
    cout << "\n";
    cout << " _" << tablero[0] << "_|_" << tablero[1] << "_|_" << tablero[2] << "_" << endl;
    cout << " _" << tablero[3] << "_|_" << tablero[4] << "_|_" << tablero[5] << "_" << endl;
    cout << "  " << tablero[6] << " | " << tablero[7] << " | " << tablero[8] << " " << endl;
    cout << "\n";
}

bool hayGanador(char s) {
    int lineas[8][3] = {
        {0,1,2},{3,4,5},{6,7,8},
        {0,3,6},{1,4,7},{2,5,8},
        {0,4,8},{2,4,6}
    };
    for (int i = 0; i < 8; i++) {
        if (tablero[lineas[i][0]] == s &&
            tablero[lineas[i][1]] == s &&
            tablero[lineas[i][2]] == s)
            return true;
    }
    return false;
}

bool tableroLleno() {
    for (int i = 0; i < 9; i++)
        if (tablero[i] == ' ') return false;
    return true;
}

class Jugador {
private:
    string nombre;
    char simbolo;
public:
    Jugador(string n, char s) {
        nombre = n;
        simbolo = s;
    }
    string getNombre() {
        return nombre;
    }
    char getSimbolo() {
        return simbolo;
    }
    int pedirCasilla() {
        int casilla;
        cout << nombre << " (" << simbolo << "), elige casilla (1-9): ";
        cin >> casilla;
        while (casilla < 1 || casilla > 9 || tablero[casilla - 1] != ' ') {
            if (casilla < 1 || casilla > 9)
                cout << "Numero invalido. Elige entre 1 y 9: ";
            else
                cout << "Esa casilla ya esta ocupada. Elige otra: ";
            cin >> casilla;
        }
        return casilla - 1;
    }
};

int main() {
    string n1, n2;
    cout << "=== TRES EN RAYA ===" << endl;
    cout << "Nombre jugador 1 (X): ";
    cin >> n1;
    cout << "Nombre jugador 2 (O): ";
    cin >> n2;

    Jugador j1(n1, 'X');
    Jugador j2(n2, 'O');

    cout << "\nCasillas numeradas del 1 al 9 (fila por fila)." << endl;

    int turno = 0;
    bool jugando = true;

    while (jugando) {
        mostrarTablero();
        Jugador& actual = (turno % 2 == 0) ? j1 : j2;
        int pos = actual.pedirCasilla();
        tablero[pos] = actual.getSimbolo();

        if (hayGanador(actual.getSimbolo())) {
            mostrarTablero();
            cout << "*** " << actual.getNombre() << " gana! ***" << endl;
            jugando = false;
        } else if (tableroLleno()) {
            mostrarTablero();
            cout << "Empate!" << endl;
            jugando = false;
        }
        turno++;
    }
    return 0;
}