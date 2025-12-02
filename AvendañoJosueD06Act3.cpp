#include <iostream>
#include <windows.h>
#include <string>
#include <unordered_set>
#include <queue>

using namespace std;

struct Proceso {
    string nombre;
    string operacion;
    int numero1;
    int numero2;
    int resultado;
    int tiempoEstimado;
    int numeroPrograma;
    int colaActual;
    int tiempoTranscurrido;
};

const int maxProcesosPorCola = 5;
const int maxColas = 4;
queue<Proceso> colas[maxColas];
unordered_set<int> numerosProgramaUtilizados;

int totalProcesos;
int totalLotes;
int lotesRestantes;
int temporizador = 0;
int contadorTiempo = 0;
int contadorGlobal = 0;

bool validarEntradaEntera(char* entrada) {
    int i = 0;
    if (*entrada == '-' || *entrada == '+') {
        i++;
    }
    while (*(entrada + i) != '\0') {
        if (*(entrada + i) < '0' || *(entrada + i) > '9') {
            return false;
        }
        i++;
    }
    return true;
}

void gotoxy(int x, int y) {
    HANDLE manejadorConsola;
    manejadorConsola = GetStdHandle(STD_OUTPUT_HANDLE);
    COORD dwPos;
    dwPos.X = x;
    dwPos.Y = y;
    SetConsoleCursorPosition(manejadorConsola, dwPos);
}

void imprimirContadorGlobal() {
    gotoxy(80, 13);
    cout << "Contador Global: " << contadorGlobal;
}

void ingresarDatosLotes() {
    char entradaTotalProcesos[100];
    gotoxy(1, 1);
    cout << "Ingrese el numero de procesos: ";
    cin >> entradaTotalProcesos;

    while (!validarEntradaEntera(entradaTotalProcesos)) {
        gotoxy(1, 1);
        cout << "                                                 ";
        gotoxy(1, 1);
        cout << "Ingrese el numero de procesos de nuevo: ";
        cin >> entradaTotalProcesos;
    }

    totalProcesos = atoi(entradaTotalProcesos);
    totalLotes = totalProcesos % maxProcesosPorCola == 0 ? totalProcesos : totalProcesos + (maxProcesosPorCola - (totalProcesos % maxProcesosPorCola));
    lotesRestantes = totalLotes / maxProcesosPorCola;
    lotesRestantes = totalLotes - (lotesRestantes * (maxProcesosPorCola - 1));

    int colaActual = 0;
    for (int i = 1; i <= totalProcesos; ++i) {
        Proceso nuevoProceso;
        system("cls");

        gotoxy(1, 1);
        cout << "Proceso #" << i << ":" << endl;
        gotoxy(1, 3);
        cout << "Ingrese el nombre del proceso: ";
        cin >> nuevoProceso.nombre;
        nuevoProceso.colaActual = colaActual + 1;

        do {
            gotoxy(1, 5);
            cout << "                                                                                                    ";
            gotoxy(1, 5);
            cout << "Ingrese la operacion a realizar (+, -, *, /, residuo, porcentaje): ";
            cin >> nuevoProceso.operacion;
        } while (nuevoProceso.operacion != "+" && nuevoProceso.operacion != "-" && nuevoProceso.operacion != "*" && nuevoProceso.operacion != "/" && nuevoProceso.operacion != "residuo" && nuevoProceso.operacion != "porcentaje");

        gotoxy(1, 7);
        cout << "Ingrese el primer numero: ";
        char entradaNumero1[100];
        cin >> entradaNumero1;

        while (!validarEntradaEntera(entradaNumero1)) {
            gotoxy(1, 7);
            cout << "Ingrese el primer numero de nuevo: ";
            cin >> entradaNumero1;
        }

        nuevoProceso.numero1 = atoi(entradaNumero1);

        gotoxy(1, 9);
        cout << "Ingrese el segundo numero: ";
        char entradaNumero2[100];
        cin >> entradaNumero2;

        while (!validarEntradaEntera(entradaNumero2)) {
            gotoxy(1, 9);
            cout << "                                                                     ";
            gotoxy(1, 9);
            cout << "Ingrese el segundo numero de nuevo: ";
            cin >> entradaNumero2;
        }

        nuevoProceso.numero2 = atoi(entradaNumero2);

        if (nuevoProceso.operacion == "/") {
            while (nuevoProceso.numero2 == 0) {
                gotoxy(1, 9);
                cout << "                                                                     ";
                gotoxy(1, 9);
                cout << "Ingrese el segundo numero de nuevo: ";
                cin >> nuevoProceso.numero2;
            }
        }

        if (nuevoProceso.operacion == "+") {
            nuevoProceso.resultado = nuevoProceso.numero1 + nuevoProceso.numero2;
        } else if (nuevoProceso.operacion == "-") {
            nuevoProceso.resultado = nuevoProceso.numero1 - nuevoProceso.numero2;
        } else if (nuevoProceso.operacion == "*") {
            nuevoProceso.resultado = nuevoProceso.numero1 * nuevoProceso.numero2;
        } else if (nuevoProceso.operacion == "/") {
            nuevoProceso.resultado = nuevoProceso.numero1 / nuevoProceso.numero2;
        } else if (nuevoProceso.operacion == "residuo") {
            nuevoProceso.resultado = nuevoProceso.numero1 % nuevoProceso.numero2;
        } else if (nuevoProceso.operacion == "porcentaje") {
            nuevoProceso.resultado = (nuevoProceso.numero1 * nuevoProceso.numero2) / 100;
        } else {
            gotoxy(1, 11);
            cout << "Operacion no valida" << endl;
        }

        gotoxy(1, 11);
        cout << "Ingrese el tiempo maximo estimado (mayor a 0): ";
        cin >> nuevoProceso.tiempoEstimado;

        while (nuevoProceso.tiempoEstimado <= 0) {
            gotoxy(1, 11);
            cout << "Ingrese el tiempo maximo estimado (mayor a 0) de nuevo: ";
            cin >> nuevoProceso.tiempoEstimado;
        }

        do {
            gotoxy(1, 13);
            cout << "Ingrese el numero de programa (unico): ";
            cin >> nuevoProceso.numeroPrograma;
        } while (numerosProgramaUtilizados.count(nuevoProceso.numeroPrograma) > 0);

        numerosProgramaUtilizados.insert(nuevoProceso.numeroPrograma);
        colas[colaActual].push(nuevoProceso);

        if (colas[colaActual].size() >= maxProcesosPorCola) {
            colaActual = (colaActual + 1) % maxColas;
        }
    }
}

void imprimirDatos() {
    int totalProcesosRestantes = totalProcesos;
    int lotesRestantesTemp = lotesRestantes;
    int y = 7;

    for (int i = 0; i < maxColas; i++) {
        gotoxy(1, 1);
        cout << "Lotes restantes: " << lotesRestantesTemp;
        int x = 3;

        if (!colas[i].empty()) {
            gotoxy(3, 3);
            cout << "Lote #" << i + 1 << endl;

            queue<Proceso> colaTemporal = colas[i];
            while (!colaTemporal.empty()) {
                Proceso procesoActual = colaTemporal.front();
                colaTemporal.pop();

                gotoxy(3, y);
                cout << "ID: " << procesoActual.numeroPrograma;
                gotoxy(6, y + 2);
                cout << "TME: " << procesoActual.tiempoEstimado;
                y += 4;
            }

            while (!colas[i].empty()) {
                Proceso procesoActual = colas[i].front();

                gotoxy(12, 3);
                cout << "Ejec";
                gotoxy(12, 5);
                cout << "Nn "; // nombre
                gotoxy(12, 7);
                cout << "ID";
                gotoxy(12, 9);
                cout << "Ope";
                gotoxy(12, 11);
                cout << "TME";
                gotoxy(12, 13);
                cout << "TT";
                gotoxy(12, 15);
                cout << "TR";
                gotoxy(18, 5);
                cout << procesoActual.nombre;
                gotoxy(18, 7);
                cout << procesoActual.numeroPrograma;
                gotoxy(18, 9);
                cout << procesoActual.operacion;
                gotoxy(18, 11);
                cout << procesoActual.tiempoEstimado;
                gotoxy(80, 5);
                cout << "Procesos restantes";
                gotoxy(80, 7);
                cout << "            ";
                gotoxy(80, 7);
                cout << totalProcesosRestantes;

                int tiempoRestante = procesoActual.tiempoEstimado;
                int tiempoTranscurrido = 0;

                while (tiempoRestante > 0) {
                    gotoxy(18, 13);
                    cout << tiempoTranscurrido;
                    gotoxy(18, 15);
                    cout << "   ";
                    gotoxy(18, 15);
                    cout << tiempoRestante;
                    gotoxy(80, 9);
                    cout << "Tiempo total";
                    gotoxy(80, 11);
                    cout << temporizador;
                    gotoxy(80, 11);
                    cout << contadorTiempo;
                    gotoxy(80, 13);
                    cout << "Contador Global: " << contadorGlobal;
                    tiempoRestante -= 1;
                    temporizador += 1;
                    contadorTiempo += 1;
                    contadorGlobal += 1;
                    Sleep(1000);
                }

                totalProcesosRestantes -= 1;

                gotoxy(34, 3);
                cout << "Terminados";
                gotoxy(34, 5);
                cout << "ID";
                gotoxy(38, 5);
                cout << "Ope";
                gotoxy(60, 5);
                cout << "Res";
                gotoxy(74, 5);
                cout << "Lote";
                gotoxy(34, y);
                cout << "      ";
                gotoxy(34, y);
                cout << procesoActual.numeroPrograma;
                gotoxy(38, y);
                cout << "      ";
                gotoxy(38, y);
                cout << procesoActual.numero1 << procesoActual.operacion << procesoActual.numero2;
                gotoxy(60, y);
                cout << "      ";
                gotoxy(60, y);
                cout << procesoActual.resultado;
                gotoxy(66, y);
                cout << "      ";
                gotoxy(74, y);
                cout << procesoActual.colaActual;
                y += 2;

                gotoxy(3, x);
                cout << "       ";
                x += 2;
                colas[i].pop();
            }

            int contador = 0;
            int porY = 9;

            while (contador <= 5) {
                gotoxy(3, porY);
                cout << "       ";
                porY += 2;
                contador++;
            }
        }

        lotesRestantesTemp -= 1;
    }

    totalProcesosRestantes = 0;

    gotoxy(80, 7);
    cout << "            ";
    gotoxy(18, 13);
    cout << "   ";
    gotoxy(18, 13);
    cout << "0";
    gotoxy(80, 11);
    cout << temporizador;
    gotoxy(18, 15);
    cout << "0";
    gotoxy(1, 1);
    cout << "Lotes restantes: " << "    ";
    gotoxy(1, 1);
    cout << "Lotes restantes: " << 0;
}

int main() {
    HWND ventanaConsola = GetConsoleWindow();
    RECT escritorio;
    GetWindowRect(GetDesktopWindow(), &escritorio);
    MoveWindow(ventanaConsola, escritorio.left, escritorio.top, escritorio.right, escritorio.bottom, TRUE);
    system("pause");

    imprimirContadorGlobal();

    ingresarDatosLotes();
    system("cls");

    imprimirDatos();
    gotoxy(80, 30);
    system("pause");
    system("cls");
    return 0;
}
