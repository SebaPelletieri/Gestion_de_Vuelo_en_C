#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "pila.h"
#include <math.h>
#include <time.h>
//-------------------ESTRUCTURAS--------
typedef struct
{
    int mesIda;
    int diaIda;
    int mesVuelta;
    int diaVuelta;
    int idVuelo;
    int activado; // 1 = activado 0 = desactivado
} fecha;

typedef struct
{
    int claseVuelo; // 1(Economica) - 2(Bussines) - 3(Primera Clase)
    fecha salida;
    fecha vuelta;
    float precio;
    char escala; // S (con escala) o N (sin escala)
    int pais;
    int tiempoLlegada;
    Pila butaca; // Economicas: 35 - Bussines: 10 - Primera Clase: 5
    int idVuelo;
    int cantidadPasajeros;
} vuelos;

typedef struct
{
    int activado; // 1 = activado 0 = desactivado
    char nombreYapellido[30];
    int pin;
    vuelos infoVuelo;
} pasajeros;

//-------------------CONSTANTES---------
const char enye = 168;      // poner printf("%c bla bla", enye) y se pone ¿
const char enieMayus = 165; // poner printf("%c bla bla", enieMayus) y se pone la Ñ
const char enieMinus = 164; // poner printf("%c bla bla", enieMinus) y se pone la ñ
//-------------------PROTOTIPADO--------
void cargarArchivoPasajerosYArchivoVuelos (char archivoPasajeros[], char archivoVuelos[], char arregloDestinoPais[][30], char arregloDestinoCapital[][30], fecha arregloFecha[], char archivoFecha[], int *validazos);
void mostrarPasajeros (pasajeros usuario);
void mostrarArchivoPasajeros (char archivoPasajeros[]);
int  validarUsuario(char archivoPasajeros[], char user[]);
int  validarPin(char archivoPasajeros[], int pin);
int  cargarArregloFecha (fecha arregloFecha[],int dimension);
void mostrarFecha (fecha fechita);
void mostrarArregloFecha (fecha arregloFecha[], int validosFecha);
void mostrarArregloDestinos (char arregloDestinoPais[][30], char arregloDestinoCapital[][30]);
void mostrarPreciosEscalas (char arregloDestinoPais[][30], char arregloDestinoCapital[][30]);
void modificarNombreUsuario (char archivoPasajeros[], char archivoFechas[], char nombreNuevo[], char user[]);
void modificarPinUsuario (char archivoPasajero[], char archivoFechas[], int pinNuevo, int pinUser);
void mostrarViaje (vuelos viaje);
void mostrarArchivoVuelos (char archivoVuelos[]);
void eliminarRegistro (char archivoPasajeros[], char archivoFecha[], char user[]);
void mostrarPorUser(char archivoPasajero[], char archivoFecha[], char user[]);
void mostrarArregloFechazas (fecha arregloSalida[], int validosFecha);
fecha cargarArchivoFecha (char archivoFechas[], fecha arregloFecha[], int validosFecha, int *validazos);
void mostrarArchivoFechas (char archivoFechas[]);
void mostrarDatosVuelo(char archivoPasajero[], char archivoFechas[], int pasaje);
void mostrarPorIdVuelo (char archivoFechas[], int idVuelo);
void cargaButacas(Pila *butacas);
Pila reserva_asientos(Pila *butacas, int *cantidad, int claseVuelo);
int pasarPilaArreglo(Pila butacas, int arreglo[], int dimension);
int buscarMenor(int array[], int pos, int validos);
void ordenamiento_seleccion(int array[], int validos);
void mostrarArregloEntero(int arreglo[], int validos);
void borrarDato (char archivoFecha[], int idVuelo);

//---------------------MAIN------------
int main()
{
    srand(time(NULL));
    char archivoPasajeros[30] = {"archivoPasajeros.dat"};
    char archivoVuelos[30] = {"archivoVuelos.dat"};
    char archivoFecha[30] = {"archivoFechas.dat"};
    fecha arregloFecha[20];
    char user[30], nombreNuevo[30]; //Arreglo para validar el usuario
    int  eleccionUsuario=0, pinUsuario=0, usuario=0, pinUser=0, pinNuevo, seguir = 9, cambioUsuario, menu = 0, contadorPin = 0, validazos=0;
    char arregloDestinoPais[10][30] = {"Alemania", "Brasil", "China", "Francia", "Inglaterra", "Italia", "Japon", "Nueva Zelanda", "Portugal", "Turquia"};
    char arregloDestinoCapital[10][30] = {"Berlin", "Brasilia", "Pekin", "Paris", "Londres", "Roma", "Tokio", "Wellington", "Lisboa", "Ankara"};

    while (seguir == 9)
    {
        printf("\t _______  ___   _______  __    _  __   __  _______  __    _  ___   ______   _______  _______ \n");
        printf("\t|  _    ||   | |       ||  |  | ||  | |  ||       ||  |  | ||   | |      | |       ||       |\n");
        printf("\t| |_|   ||   | |    ___||   |_| ||  |_|  ||    ___||   |_| ||   | |  _    ||   _   ||  _____|\n");
        printf("\t|      | |   | |   |___ |       ||       ||   |___ |       ||   | | | |   ||  | |  || |_____ \n");
        printf("\t|  _   | |   | |    ___||  _    ||       ||    ___||  _    ||   | | |_|   ||  |_|  ||_____  |\n");
        printf("\t| |_|   ||   | |   |___ | | |   | |     | |   |___ | | |   ||   | |       ||       | _____| |\n");
        printf("\t|_______||___| |_______||_|  |__|  |___|  |_______||_|  |__||___| |______| |_______||_______|\n");
        printf("\t\n");
        printf("\tA continuacion seleccione:\n");
        printf("\t[1]---> Si quiere crear un usuario nuevo y/o comprar un pasaje de avion:\n");
        printf("\t[2]---> Si quiere ingresar con su usuario para ver sus vuelos y/o para modificar sus datos de ingreso:\n");
        printf("\t[3]---> Si quiere ver las ofertas de vuelo disponibles:\n");
        printf("\t[?]---> Su eleccion: ");
        fflush(stdin);
        scanf("%i",&eleccionUsuario);
        printf("\n");
        while (eleccionUsuario != 1 && eleccionUsuario != 2 && eleccionUsuario != 3 && eleccionUsuario != 4)
        {
            printf("\tLa opcion ingresada es incorrecta, por favor ingrese una opcion correcta: ");
            fflush(stdin);
            scanf("%i", &eleccionUsuario);
        }
        switch(eleccionUsuario)
        {
        case 1:
            //CARGA DE USUSARIOS:
            cargarArchivoPasajerosYArchivoVuelos(archivoPasajeros, archivoVuelos, arregloDestinoPais, arregloDestinoCapital, arregloFecha, archivoFecha, &validazos);
            break;
        case 2:
            //BUSQUEDA DE USUARIO:
            printf("\tIngrese su usuario: ");
            fflush(stdin);
            gets(user);
            usuario=validarUsuario(archivoPasajeros, user);

            while(usuario==0)
            {
                printf("\tSu usuario es incorrecto, por favor ingreselo nuevamente: ");
                fflush(stdin);
                gets(user);
                usuario=validarUsuario(archivoPasajeros, user);
            }

            printf("\tIngrese su pin de 6 digitos: ");
            scanf("%i", &pinUsuario);
            pinUser=validarPin(archivoPasajeros, pinUsuario);
            while(pinUser==0)
            {
                printf("\tSu pin es incorrecto, por favor ingreselo nuevamente: ");
                scanf("%i", &pinUsuario);
                pinUser=validarPin(archivoPasajeros, pinUsuario);
            }
            menu = 0;
            while (menu == 0)
            {
                printf("\tBienvenido/a: %s\n", user);
                printf("\tSeleccione la tarea que desea realizar:\n");
                printf("\t[1]---> Cambiar el nombre de usuario:\n\t[2]---> Cambiar el pin de inicio:\n\t[3]---> Ver sus datos de vuelo:\n\t[4]---> Borrar sus datos de vuelo:\n\t[5]---> Volver al menu principal\n");
                printf("\tSu eleccion---> ");
                fflush(stdin);
                scanf("%i", &cambioUsuario);
                if (cambioUsuario == 1)
                {
                    printf("\tIngrese el nuevo nombre: ");
                    fflush(stdin);
                    gets(nombreNuevo);
                    modificarNombreUsuario (archivoPasajeros, archivoFecha, nombreNuevo, user);
                    strcpy(user, nombreNuevo);
                }
                else if (cambioUsuario == 2)
                {
                    printf("\tIngrese el nuevo pin que quiere guardar: ");
                    fflush(stdin);
                    scanf("%i", &pinNuevo);
                    contadorPin = (log10(pinNuevo) + 1);
                    while (contadorPin != 6)
                    {
                        printf("\tEl pin ingresado no tiene 6 digitos, por favor ingrese una nueva: ");
                        fflush(stdin);
                        scanf("%i", &pinNuevo);
                        contadorPin = (log10(pinNuevo) + 1);
                    }
                    modificarPinUsuario (archivoPasajeros, archivoFecha, pinNuevo, pinUsuario);
                }
                else if (cambioUsuario == 3)
                {
                    mostrarPorUser(archivoPasajeros, archivoFecha, user);
                }
                else if (cambioUsuario == 4)
                {
                    eliminarRegistro(archivoPasajeros, archivoFecha, user);
                }
                else if (cambioUsuario == 5)
                {
                    menu = 1;
                    seguir = 9;
                }
                if (menu == 0)
                {
                    printf("\tPresione 0 si quiere volver a ver el menu de cambio: ");
                    fflush(stdin);
                    scanf("%i", &menu);
                    while (menu != 0)
                    {
                        printf("\tEl numero ingresado es incorrecto, por favor ingrese 0 para volver al menu de modificaciones: ");
                        fflush(stdin);
                        scanf("%i", &menu);
                    }
                    system("cls");
                }
            }
            break;
        case 3:
            //OFERTAS PARA EL USUARIO:
            printf("\tLos vuelos disponibles son los siguientes:\n");
            mostrarArregloDestinos(arregloDestinoPais, arregloDestinoCapital);
            mostrarPreciosEscalas(arregloDestinoPais, arregloDestinoCapital);
            break;
        case 4:
            //MUESTRA DEL ARCHIVO PARA EL PROGRAMADOR
            printf("\tArchivo de usuarios:\n");
            mostrarArchivoPasajeros(archivoPasajeros);
            printf("\tArchivo de fechas:\n");
            mostrarArchivoFechas(archivoFecha);
            break;
        default:
            printf("\tNumero incorrecto por favor ingrese otro: \n");
            break;
        }
        if (cambioUsuario != 6)
        {
            printf("\tPresione 9 para volver al menu principal o 0 para terminar el programa: ");
            fflush(stdin);
            scanf("%i", &seguir);
            if (seguir == 0)
            {
                return 0;
            }
            while (seguir != 0 && seguir != 9)
            {
                printf("\tEl numero ingresado es incorrecto\n\tPresione 9 para volver al menu principal o 0 para terminar el programa:");
                fflush(stdin);
                scanf("%i", &seguir);
                if (seguir == 0)
                {
                    return 0;
                }
            }
        }
        else
        {
            cambioUsuario = 0;
        }
        system("cls");
    }
    return 0;
}
///---------------------------------------------------------------------------------CARGA DE ARCHIVO-----------------------------------------------------------------------------------------------///

void cargarArchivoPasajerosYArchivoVuelos (char archivoPasajeros[], char archivoVuelos[], char arregloDestinoPais[][30], char arregloDestinoCapital[][30], fecha arregloFecha[], char archivoFecha[], int *validazos)
{
    FILE *archivo;
    FILE *archivo2;
    vuelos viaje;
    pasajeros usuario;
    fecha fechita;
    char seguir = 's';
    int contador = 0, pasaje = 0, flag=0;
    int validosFecha, vuelito, dim = 50, validos;
    Pila destinos, asientos;
    inicpila(&asientos);
    inicpila(&destinos);
    cargaButacas(&asientos);
    int arregloButacas[dim];
    archivo = fopen(archivoPasajeros, "ab");
    archivo2 = fopen(archivoVuelos, "ab");
    if (archivo != NULL && archivo2 != NULL)
    {
        while (seguir == 's' || seguir == 'S')
        {
            printf("\tIngrese su nombre por favor: ");
            fflush(stdin);
            gets(usuario.nombreYapellido);
            flag = validarUsuario(archivoPasajeros, usuario.nombreYapellido);
            while(flag==1)
            {
                printf("\tYa existe un usuario registrado con ese nombre, a continuacion ingrese otro: ");
                fflush(stdin);
                gets(usuario.nombreYapellido);
                flag = validarUsuario(archivoPasajeros, usuario.nombreYapellido);
            }

            printf("\tIngrese un pin nuevo de 6 digitos por favor: ");
            fflush(stdin);
            scanf("%i", &usuario.pin);
            contador = (log10(usuario.pin) + 1);
            while (contador != 6)
            {
                printf("\tEl pin ingresado no tiene 6 digitos, por favor ingrese una nueva: ");
                fflush(stdin);
                scanf("%i", &usuario.pin);
                contador = (log10(usuario.pin) + 1);
            }
            vuelito = rand()%1000;
            viaje.idVuelo = vuelito;
            usuario.infoVuelo.idVuelo = viaje.idVuelo;
            *validazos = usuario.infoVuelo.idVuelo;

            printf("\n");

            validosFecha = cargarArregloFecha (arregloFecha, 30);
            fechita = cargarArchivoFecha(archivoFecha, arregloFecha, validosFecha, validazos);
            printf("\n");
            mostrarArregloDestinos(arregloDestinoPais, arregloDestinoCapital);
            mostrarPreciosEscalas (arregloDestinoPais, arregloDestinoCapital);

            printf("\tIngrese el destino del viaje (1-10): ");
            fflush(stdin);
            scanf("\t%i", &viaje.pais);
            while (viaje.pais <= 0 || viaje.pais > 10)
            {
                printf("\tEl numero que ingreso es incorrecto por favor ingrese el numero correspondiente: ");
                fflush(stdin);
                scanf("\t%i", &viaje.pais);
            }
            usuario.infoVuelo.pais = viaje.pais;
            printf("\tIndique que clase de vuelo quiere sacar: (1 - Economica) (2 - Bussiness) (3 - Primera Clase): ");
            fflush(stdin);
            scanf("\t%i", &viaje.claseVuelo);
            while (viaje.claseVuelo <= 0 || viaje.claseVuelo > 3)
            {
                printf("\tLa clase ingresada es incorrecta, por favor elija la que corresponda: ");
                fflush(stdin);
                scanf("\t%i", &viaje.claseVuelo);
            }
            usuario.infoVuelo.claseVuelo = viaje.claseVuelo;


            if(viaje.claseVuelo == 1)
            {
                printf("\tIngrese la cantidad de pasajero (MAXIMO 35 PASAJEROS): ");
                fflush(stdin);
                scanf("\t%i", &viaje.cantidadPasajeros);
                while (viaje.cantidadPasajeros <= 0 || viaje.cantidadPasajeros > 35)
                {
                    printf("\tLa cantidad de pasajeros ingresada es incorrecta, por favor ingrese una cantidad valida: ");
                    fflush(stdin);
                    scanf("\t%i", &viaje.cantidadPasajeros);
                }
            }
            else if(viaje.claseVuelo == 2)
            {
                printf("\tIngrese la cantidad de pasajero (MAXIMO 10 PASAJEROS): ");
                fflush(stdin);
                scanf("\t%i", &viaje.cantidadPasajeros);
                while (viaje.cantidadPasajeros <= 0 || viaje.cantidadPasajeros > 10)
                {
                    printf("\tLa cantidad de pasajeros ingresada es incorrecta, por favor ingrese una cantidad valida: ");
                    fflush(stdin);
                    scanf("\t%i", &viaje.cantidadPasajeros);
                }
            }
            else if(viaje.claseVuelo == 3)
            {
                printf("\tIngrese la cantidad de pasajero (MAXIMO 5 PASAJEROS): ");
                fflush(stdin);
                scanf("\t%i", &viaje.cantidadPasajeros);
                while (viaje.cantidadPasajeros <= 0 || viaje.cantidadPasajeros > 5)
                {
                    printf("\tLa cantidad de pasajeros ingresada es incorrecta, por favor ingrese una cantidad valida: ");
                    fflush(stdin);
                    scanf("\t%i", &viaje.cantidadPasajeros);
                }
            }

            usuario.infoVuelo.cantidadPasajeros = viaje.cantidadPasajeros;

            if (viaje.pais == 1)
            {
                viaje.tiempoLlegada = 16;
            }
            else if (viaje.pais == 2)
            {
                viaje.tiempoLlegada = 3;
            }
            else if (viaje.pais == 3)
            {
                viaje.tiempoLlegada = 25;
            }
            else if (viaje.pais == 4)
            {
                viaje.tiempoLlegada = 13;

            }
            else if (viaje.pais == 5)
            {
                viaje.tiempoLlegada = 15;
            }
            else if (viaje.pais == 6)
            {
                viaje.tiempoLlegada = 13;
            }
            else if (viaje.pais == 7)
            {
                viaje.tiempoLlegada = 27;
            }
            else if (viaje.pais == 8)
            {
                viaje.tiempoLlegada = 20;
            }
            else if (viaje.pais == 9)
            {
                viaje.tiempoLlegada = 13;
            }
            else if (viaje.pais == 10)
            {
                viaje.tiempoLlegada = 20;
            }

            usuario.infoVuelo.tiempoLlegada = viaje.tiempoLlegada;

            if(usuario.infoVuelo.pais != 2)
            {
                printf("\tIngrese S si quiere un vuelo con escala o N si prefiere sin escala: ");
                fflush(stdin);
                scanf("%c", &viaje.escala);
                while (viaje.escala != 's' && viaje.escala != 'S' && viaje.escala != 'N' && viaje.escala != 'n')
                {
                    printf("\tLa opcion que ingreso es incorrecta, ingrese una opcion correcta: ");
                    fflush(stdin);
                    scanf("%c", &viaje.escala);
                }
                usuario.infoVuelo.escala = viaje.escala;
            }
            else
            {
                usuario.infoVuelo.escala = 'n';
            }

            if (viaje.pais == 1)
            {
                if (viaje.escala == 'S' || viaje.escala == 's')
                {
                    if (viaje.claseVuelo == 1)
                    {
                        viaje.precio = 2500 * usuario.infoVuelo.cantidadPasajeros;
                    }
                    else if (viaje.claseVuelo == 2)
                    {
                        viaje.precio = 4500 * usuario.infoVuelo.cantidadPasajeros;
                    }
                    else if (viaje.claseVuelo == 3)
                    {
                        viaje.precio = 6000 * usuario.infoVuelo.cantidadPasajeros;
                    }
                }
                else
                {
                    if (viaje.claseVuelo == 1)
                    {
                        viaje.precio = 3000 * usuario.infoVuelo.cantidadPasajeros;
                    }
                    else if (viaje.claseVuelo == 2)
                    {
                        viaje.precio = 5000 * usuario.infoVuelo.cantidadPasajeros;
                    }
                    else if (viaje.claseVuelo == 3)
                    {
                        viaje.precio = 6500 * usuario.infoVuelo.cantidadPasajeros;
                    }
                }
            }
            else if (viaje.pais == 2)
            {
                if (viaje.claseVuelo == 1)
                {
                    viaje.precio = 1200 * usuario.infoVuelo.cantidadPasajeros;
                }
                else if (viaje.claseVuelo == 2)
                {
                    viaje.precio = 1500 * usuario.infoVuelo.cantidadPasajeros;
                }
                else if (viaje.claseVuelo == 3)
                {
                    viaje.precio = 2000 * usuario.infoVuelo.cantidadPasajeros;
                }
            }
            else if (viaje.pais == 3)
            {
                if (viaje.escala == 'S' || viaje.escala == 's')
                {
                    if (viaje.claseVuelo == 1)
                    {
                        viaje.precio = 3500 * usuario.infoVuelo.cantidadPasajeros;
                    }
                    else if (viaje.claseVuelo == 2)
                    {
                        viaje.precio = 4500 * usuario.infoVuelo.cantidadPasajeros;
                    }
                    else if (viaje.claseVuelo == 3)
                    {
                        viaje.precio = 6000 * usuario.infoVuelo.cantidadPasajeros;
                    }
                }
                else
                {
                    if (viaje.claseVuelo == 1)
                    {
                        viaje.precio = 5000 * usuario.infoVuelo.cantidadPasajeros;
                    }
                    else if (viaje.claseVuelo == 2)
                    {
                        viaje.precio = 6000 * usuario.infoVuelo.cantidadPasajeros;
                    }
                    else if (viaje.claseVuelo == 3)
                    {
                        viaje.precio = 7500 * usuario.infoVuelo.cantidadPasajeros;
                    }
                }
            }
            else if (viaje.pais == 4)
            {
                if (viaje.escala == 'S' || viaje.escala == 's')
                {
                    if (viaje.claseVuelo == 1)
                    {
                        viaje.precio = 1000 * usuario.infoVuelo.cantidadPasajeros;
                    }
                    else if (viaje.claseVuelo == 2)
                    {
                        viaje.precio = 1600 * usuario.infoVuelo.cantidadPasajeros;
                    }
                    else if (viaje.claseVuelo == 3)
                    {
                        viaje.precio = 3200 * usuario.infoVuelo.cantidadPasajeros;
                    }
                }
                else
                {
                    if (viaje.claseVuelo == 1)
                    {
                        viaje.precio = 1500 * usuario.infoVuelo.cantidadPasajeros;
                    }
                    else if (viaje.claseVuelo == 2)
                    {
                        viaje.precio = 2400 * usuario.infoVuelo.cantidadPasajeros;
                    }
                    else if (viaje.claseVuelo == 3)
                    {
                        viaje.precio = 4000 * usuario.infoVuelo.cantidadPasajeros;
                    }
                }
            }
            else if (viaje.pais == 5)
            {
                if (viaje.escala == 'S' || viaje.escala == 's')
                {
                    if (viaje.claseVuelo == 1)
                    {
                        viaje.precio = 850 * usuario.infoVuelo.cantidadPasajeros;
                    }
                    else if (viaje.claseVuelo == 2)
                    {
                        viaje.precio = 2000 * usuario.infoVuelo.cantidadPasajeros;
                    }
                    else if (viaje.claseVuelo == 3)
                    {
                        viaje.precio = 4000 * usuario.infoVuelo.cantidadPasajeros;
                    }
                }
                else
                {
                    if (viaje.claseVuelo == 1)
                    {
                        viaje.precio = 1500 * usuario.infoVuelo.cantidadPasajeros;
                    }
                    else if (viaje.claseVuelo == 2)
                    {
                        viaje.precio = 3000 * usuario.infoVuelo.cantidadPasajeros;
                    }
                    else if (viaje.claseVuelo == 3)
                    {
                        viaje.precio = 5000 * usuario.infoVuelo.cantidadPasajeros;
                    }
                }
            }
            else if (viaje.pais == 6)
            {
                if (viaje.escala == 'S' || viaje.escala == 's')
                {
                    if (viaje.claseVuelo == 1)
                    {
                        viaje.precio = 1000 * usuario.infoVuelo.cantidadPasajeros;
                    }
                    else if (viaje.claseVuelo == 2)
                    {
                        viaje.precio = 1500 * usuario.infoVuelo.cantidadPasajeros;
                    }
                    else if (viaje.claseVuelo == 3)
                    {
                        viaje.precio = 2500 * usuario.infoVuelo.cantidadPasajeros;
                    }
                }
                else
                {
                    if (viaje.claseVuelo == 1)
                    {
                        viaje.precio = 1800 * usuario.infoVuelo.cantidadPasajeros;
                    }
                    else if (viaje.claseVuelo == 2)
                    {
                        viaje.precio = 2500 * usuario.infoVuelo.cantidadPasajeros;
                    }
                    else if (viaje.claseVuelo == 3)
                    {
                        viaje.precio = 3500 * usuario.infoVuelo.cantidadPasajeros;
                    }
                }
            }
            else if (viaje.pais == 7)
            {
                if (viaje.escala == 'S' || viaje.escala == 's')
                {
                    if (viaje.claseVuelo == 1)
                    {
                        viaje.precio = 2000 * usuario.infoVuelo.cantidadPasajeros;
                    }
                    else if (viaje.claseVuelo == 2)
                    {
                        viaje.precio = 3600 * usuario.infoVuelo.cantidadPasajeros;
                    }
                    else if (viaje.claseVuelo == 3)
                    {
                        viaje.precio = 5000 * usuario.infoVuelo.cantidadPasajeros;
                    }
                }
                else
                {
                    if (viaje.claseVuelo == 1)
                    {
                        viaje.precio = 3000 * usuario.infoVuelo.cantidadPasajeros;
                    }
                    else if (viaje.claseVuelo == 2)
                    {
                        viaje.precio = 4000 * usuario.infoVuelo.cantidadPasajeros;
                    }
                    else if (viaje.claseVuelo == 3)
                    {
                        viaje.precio = 6500 * usuario.infoVuelo.cantidadPasajeros;
                    }
                }
            }
            else if (viaje.pais == 8)
            {
                if (viaje.escala == 'S' || viaje.escala == 's')
                {
                    if (viaje.claseVuelo == 1)
                    {
                        viaje.precio = 1500 * usuario.infoVuelo.cantidadPasajeros;
                    }
                    else if (viaje.claseVuelo == 2)
                    {
                        viaje.precio = 2500 * usuario.infoVuelo.cantidadPasajeros;
                    }
                    else if (viaje.claseVuelo == 3)
                    {
                        viaje.precio = 3000 * usuario.infoVuelo.cantidadPasajeros;
                    }
                }
                else
                {
                    if (viaje.claseVuelo == 1)
                    {
                        viaje.precio = 2500 * usuario.infoVuelo.cantidadPasajeros;
                    }
                    else if (viaje.claseVuelo == 2)
                    {
                        viaje.precio = 4000 * usuario.infoVuelo.cantidadPasajeros;
                    }
                    else if (viaje.claseVuelo == 3)
                    {
                        viaje.precio = 6000 * usuario.infoVuelo.cantidadPasajeros;
                    }
                }
            }
            else if (viaje.pais == 9)
            {
                if (viaje.escala == 'S' || viaje.escala == 's')
                {
                    if (viaje.claseVuelo == 1)
                    {
                        viaje.precio = 1200 * usuario.infoVuelo.cantidadPasajeros;
                    }
                    else if (viaje.claseVuelo == 2)
                    {
                        viaje.precio = 2200 * usuario.infoVuelo.cantidadPasajeros;
                    }
                    else if (viaje.claseVuelo == 3)
                    {
                        viaje.precio = 3200 * usuario.infoVuelo.cantidadPasajeros;
                    }
                }
                else
                {
                    if (viaje.claseVuelo == 1)
                    {
                        viaje.precio = 2000 * usuario.infoVuelo.cantidadPasajeros;
                    }
                    else if (viaje.claseVuelo == 2)
                    {
                        viaje.precio = 3000 * usuario.infoVuelo.cantidadPasajeros;
                    }
                    else if (viaje.claseVuelo == 3)
                    {
                        viaje.precio = 4000 * usuario.infoVuelo.cantidadPasajeros;
                    }
                }
            }
            else if (viaje.pais == 10)
            {
                if (viaje.escala == 'S' || viaje.escala == 's')
                {
                    if (viaje.claseVuelo == 1)
                    {
                        viaje.precio = 800 * usuario.infoVuelo.cantidadPasajeros;
                    }
                    else if (viaje.claseVuelo == 2)
                    {
                        viaje.precio = 1500 * usuario.infoVuelo.cantidadPasajeros;
                    }
                    else if (viaje.claseVuelo == 3)
                    {
                        viaje.precio = 2500 * usuario.infoVuelo.cantidadPasajeros;
                    }
                }
                else
                {
                    if (viaje.claseVuelo == 1)
                    {
                        viaje.precio = 1700 * usuario.infoVuelo.cantidadPasajeros;
                    }
                    else if (viaje.claseVuelo == 2)
                    {
                        viaje.precio = 2500 * usuario.infoVuelo.cantidadPasajeros;
                    }
                    else if (viaje.claseVuelo == 3)
                    {
                        viaje.precio = 3500 * usuario.infoVuelo.cantidadPasajeros;
                    }
                }
            }
            usuario.infoVuelo.precio = viaje.precio;
            usuario.activado = 1;
            destinos = reserva_asientos(&destinos,&viaje.cantidadPasajeros, viaje.claseVuelo);
            usuario.infoVuelo.butaca = destinos;
            validos = pasarPilaArreglo(destinos,arregloButacas,dim);
            printf("\tButacas compradas:\n\t");
            ordenamiento_seleccion(arregloButacas,validos);
            mostrarArregloEntero(arregloButacas,validos);
            fwrite(&usuario, sizeof(pasajeros), 1, archivo);
            fwrite(&viaje, sizeof(vuelos), 1, archivo2);
            pasaje++;
            printf("\n\t%cDesea sacar otro vuelo? (S/N): ",enye);
            fflush(stdin);
            scanf("%c", &seguir);
            while (seguir != 's' && seguir != 'S' && seguir != 'N' && seguir != 'n')
            {
                printf("\tLa opcion que ingreso es incorrecta, ingrese una opcion correcta: ");
                fflush(stdin);
                scanf("%c", &seguir);
            }
        }
        fclose(archivo);
        fclose(archivo2);
    }
    else
    {
        printf("\tEl archivo no se pudo abrir\n");
    }
    printf("\tEstos son sus datos de usuario y vuelo:\n");
    mostrarDatosVuelo(archivoPasajeros, archivoFecha, pasaje);

}

///---------------------------------------------------------------------------------CARGA DE ARCHIVO----------------------------------------------------------------------------------------------///
void mostrarDatosVuelo(char archivoPasajero[], char archivoFechas[], int pasaje)
{
    FILE *archi;
    FILE *archi2;
    pasajeros usuario;
    fecha viaje;
    archi = fopen(archivoPasajero,"rb");
    archi2 = fopen(archivoFechas, "rb");
    if(archi != NULL && archi2 != NULL)
    {
        printf("\n\tUsted obtuvo %i vuelos: \n", pasaje);
        fseek(archi,sizeof(pasajeros) * (-pasaje), SEEK_END);
        fseek(archi2,sizeof(fecha) * (-pasaje), SEEK_END);
        for(int i = 0; i < pasaje; i++)
        {
            printf("\tDatos de usuario:\n");
            fread(&usuario,sizeof(pasajeros),1,archi);
            mostrarPasajeros(usuario);
            puts("\tDatos de vuelo:");
            fread(&viaje,sizeof(fecha),1,archi2);
            mostrarFecha(viaje);
        }
        fclose(archi);
        fclose(archi2);
    }
    else
    {
        printf("\n\tNo se pudo mostrar sus datos");
    }
}

void mostrarPasajeros (pasajeros usuario)
{
    if(usuario.activado==1)
    {
        printf("\t--------------------------------------\n");
        printf("\tTu usuario esta ACTIVADO\n");
        printf("\tSu nombre es: %s\n", usuario.nombreYapellido);
        printf("\tSu pin es: %i\n", usuario.pin);
        if (usuario.infoVuelo.pais == 1)
        {
            printf("\tEl destino que eligio es: Berlin, Alemania\n");
            printf("\tEl tiempo de llegada es %i horas\n", usuario.infoVuelo.tiempoLlegada);
            printf("\tEl precio del vuelo es: US$%.0f\n", usuario.infoVuelo.precio);
        }
        else if (usuario.infoVuelo.pais == 2)
        {
            printf("\tEl destino que eligio es: Brasilia, Brasil\n");
            printf("\tEl tiempo de llegada es %i horas\n", usuario.infoVuelo.tiempoLlegada);
            printf("\tEl precio del vuelo es: US$%.0f\n", usuario.infoVuelo.precio);
        }
        else if (usuario.infoVuelo.pais == 3)
        {
            printf("\tEl destino que eligio es: Pekin, China\n");
            printf("\tEl tiempo de llegada es %i horas\n", usuario.infoVuelo.tiempoLlegada);
            printf("\tEl precio del vuelo es: US$%.0f\n", usuario.infoVuelo.precio);
        }
        else if (usuario.infoVuelo.pais == 4)
        {
            printf("\tEl destino que eligio es: Paris, Francia\n");
            printf("\tEl tiempo de llegada es %i horas\n", usuario.infoVuelo.tiempoLlegada);
            printf("\tEl precio del vuelo es: US$%.0f\n", usuario.infoVuelo.precio);
        }
        else if (usuario.infoVuelo.pais == 5)
        {
            printf("\tEl destino que eligio es: Londres, Inglaterra\n");
            printf("\tEl tiempo de llegada es %i horas\n", usuario.infoVuelo.tiempoLlegada);
            printf("\tEl precio del vuelo es: US$%.0f\n", usuario.infoVuelo.precio);
        }
        else if (usuario.infoVuelo.pais == 6)
        {
            printf("\tEl destino que eligio es: Roma, Italia\n");
            printf("\tEl tiempo de llegada es %i horas\n", usuario.infoVuelo.tiempoLlegada);
            printf("\tEl precio del vuelo es: US$%.0f\n", usuario.infoVuelo.precio);
        }
        else if (usuario.infoVuelo.pais == 7)
        {
            printf("\tEl destino que eligio es: Tokio, Japon\n");
            printf("\tEl tiempo de llegada es %i horas\n", usuario.infoVuelo.tiempoLlegada);
            printf("\tEl precio del vuelo es: US$%.0f\n", usuario.infoVuelo.precio);
        }
        else if (usuario.infoVuelo.pais == 8)
        {
            printf("\tEl destino que eligio es: Wellington, Nueva Zelanda\n");
            printf("\tEl tiempo de llegada es %i horas\n",usuario.infoVuelo.tiempoLlegada);
            printf("\tEl precio del vuelo es: US$%.0f\n", usuario.infoVuelo.precio);
        }
        else if (usuario.infoVuelo.pais == 9)
        {
            printf("\tEl destino que eligio es: Lisboa, Portugal\n");
            printf("\tEl tiempo de llegada es %i horas\n", usuario.infoVuelo.tiempoLlegada);
            printf("\tEl precio del vuelo es: US$%.0f\n", usuario.infoVuelo.precio);
        }
        else if (usuario.infoVuelo.pais == 10)
        {
            printf("\tEl destino que eligio es: Ankara, Tiurquia\n");
            printf("\tEl tiempo de llegada es %i horas\n", usuario.infoVuelo.tiempoLlegada);
            printf("\tEl precio del vuelo es: US$%.0f\n", usuario.infoVuelo.precio);
        }
        printf("\tSu id vuelo es: %i\n", usuario.infoVuelo.idVuelo);
        if (usuario.infoVuelo.escala == 's' || usuario.infoVuelo.escala == 'S')
        {
            printf("\tUsted selecciono un vuelo CON ESCALA\n");
        }
        else if (usuario.infoVuelo.escala == 'n' || usuario.infoVuelo.escala == 'N')
        {
            printf("\tUsted selecciono un vuelo SIN ESCALA\n");
        }
        if (usuario.infoVuelo.claseVuelo == 1)
        {
            printf("\tUsted selecciono clase Turista\n");
        }
        else if (usuario.infoVuelo.claseVuelo == 2)
        {
            printf("\tUsted selecciono clase Bussiness\n");
        }
        else
        {
            printf("\tUsted selecciono Primera Clase\n");
        }
        printf("\t--------------------------------------\n");
    }
}

void mostrarArchivoPasajeros (char archivoPasajeros[])
{
    FILE *archivo;
    pasajeros usuario;
    archivo = fopen(archivoPasajeros, "rb");
    if (archivo != NULL)
    {
        while (fread(&usuario, sizeof(pasajeros), 1, archivo) > 0)
        {
            if (usuario.activado == 1)
            {
                mostrarPasajeros(usuario);
            }
        }
        fclose(archivo);
    }
}

int validarUsuario(char archivoPasajeros[], char user[])
{
    int flagazo=0;
    FILE *archivo;
    pasajeros usuario;

    archivo=fopen(archivoPasajeros, "rb");
    if(archivo!=NULL)
    {
        while(fread(&usuario, sizeof(pasajeros), 1, archivo)>0)
        {
            if(strcmp(usuario.nombreYapellido, user)==0)
            {
                flagazo=1;
            }
        }
        fclose(archivo);
    }
    return flagazo;
}

int validarPin(char archivoPasajeros[], int pin)
{
    int flagazo=0;
    FILE *archivo;
    pasajeros usuario;

    archivo=fopen(archivoPasajeros, "rb");
    if(archivo!=NULL)
    {
        while(fread(&usuario, sizeof(pasajeros), 1, archivo) > 0)
        {
            if(usuario.pin==pin)
            {
                flagazo = 1;
            }
        }
        fclose(archivo);
    }
    return flagazo;
}

int cargarArregloFecha (fecha arregloFecha[],int dimension)
{
    int validosFecha = 0;
    int controlSalida, controlVuelta;
    int condicionSalida = 1, condicionVuelta = 1;
    if (validosFecha < dimension)
    {
        printf("\tIngrese el numero del mes de salida (1/12): ");
        fflush(stdin);
        scanf("%i", &arregloFecha[validosFecha].mesIda);
        while (arregloFecha[validosFecha].mesIda > 12 || arregloFecha[validosFecha].mesIda <= 0)
        {
            printf("\tEl mes ingresado no existe en el calendario, por favor ingrese otro: ");
            fflush(stdin);
            scanf("%i", &arregloFecha[validosFecha].mesIda);
        }
        controlSalida = arregloFecha[validosFecha].mesIda;
        printf("\tIngrese el dia de salida:\n");
        do
        {
            switch(controlSalida)
            {
            case 1:
                printf("\tElija un dia entre el 1 y el 31: ");
                fflush(stdin);
                scanf("%i", &arregloFecha[validosFecha].diaIda);
                while (arregloFecha[validosFecha].diaIda > 31 || arregloFecha[validosFecha].diaIda <= 0)
                {
                    printf("\tEnero tiene 31 dias por favor ingrese un dia que corresponda al mes: ");
                    fflush(stdin);
                    scanf("%i", &arregloFecha[validosFecha].diaIda);
                }
                condicionSalida = 0;
                break;
            case 2:
                printf("\tElija un dia entre el 1 y 28: ");
                fflush(stdin);
                scanf("%i", &arregloFecha[validosFecha].diaIda);
                while (arregloFecha[validosFecha].diaIda > 28 || arregloFecha[validosFecha].diaIda <= 0)
                {
                    printf("\tFebrero tiene 28 dias por favor ingrese un dia que corresponda al mes: ");
                    fflush(stdin);
                    scanf("%i", &arregloFecha[validosFecha].diaIda);
                }
                condicionSalida = 0;
                break;
            case 3:
                printf("\tElija un dia entre el 1 y 31: ");
                fflush(stdin);
                scanf("%i", &arregloFecha[validosFecha].diaIda);
                while (arregloFecha[validosFecha].diaIda > 31 || arregloFecha[validosFecha].diaIda <= 0)
                {
                    printf("\tMarzo tiene 31 dias por favor ingrese un dia que corresponda al mes: ");
                    fflush(stdin);
                    scanf("%i", &arregloFecha[validosFecha].diaIda);
                }
                condicionSalida = 0;
                break;
            case 4:
                printf("\tElija un dia entre el 1 y 30: ");
                fflush(stdin);
                scanf("%i", &arregloFecha[validosFecha].diaIda);
                while (arregloFecha[validosFecha].diaIda > 30 || arregloFecha[validosFecha].diaIda <= 0)
                {
                    printf("\tAbril tiene 30 dias por favor ingrese un dia que corresponda al mes: ");
                    fflush(stdin);
                    scanf("%i", &arregloFecha[validosFecha].diaIda);
                }
                condicionSalida = 0;
                break;
            case 5:
                printf("\tElija un dia entre el 1 y 31: ");
                fflush(stdin);
                scanf("%i", &arregloFecha[validosFecha].diaIda);
                while (arregloFecha[validosFecha].diaIda > 31 || arregloFecha[validosFecha].diaIda<= 0)
                {
                    printf("\tMayo tiene 31 dias por favor ingrese un dia que corresponda al mes: ");
                    fflush(stdin);
                    scanf("%i", &arregloFecha[validosFecha].diaIda);
                }
                condicionSalida = 0;
                break;
            case 6:
                printf("\tElija un dia entre el 1 y 30: ");
                fflush(stdin);
                scanf("%i", &arregloFecha[validosFecha].diaIda);
                while (arregloFecha[validosFecha].diaIda > 30 || arregloFecha[validosFecha].diaIda <= 0)
                {
                    printf("\tJunio tiene 30 dias por favor ingrese un dia que corresponda al mes: ");
                    fflush(stdin);
                    scanf("%i", &arregloFecha[validosFecha].diaIda);
                }
                condicionSalida = 0;
                break;
            case 7:
                printf("\tElija un dia entre el 1 y 31: ");
                fflush(stdin);
                scanf("%i", &arregloFecha[validosFecha].diaIda);
                while (arregloFecha[validosFecha].diaIda > 31 || arregloFecha[validosFecha].diaIda <= 0)
                {
                    printf("\tJulio tiene 31 dias por favor ingrese un dia que corresponda al mes: ");
                    fflush(stdin);
                    scanf("%i", &arregloFecha[validosFecha].diaIda);
                }
                condicionSalida = 0;
                break;
            case 8:
                printf("\tElija un dia entre el 1 y 31: ");
                fflush(stdin);
                scanf("%i", &arregloFecha[validosFecha].diaIda);
                while (arregloFecha[validosFecha].diaIda > 31 || arregloFecha[validosFecha].diaIda <= 0)
                {
                    printf("\tAgosto tiene 31 dias por favor ingrese un dia que corresponda al mes: ");
                    fflush(stdin);
                    scanf("%i", &arregloFecha[validosFecha].diaIda);
                }
                condicionSalida = 0;
                break;
            case 9:
                printf("\tElija un dia entre el 1 y 30: ");
                fflush(stdin);
                scanf("%i", &arregloFecha[validosFecha].diaIda);
                while (arregloFecha[validosFecha].diaIda > 30 || arregloFecha[validosFecha].diaIda <= 0)
                {
                    printf("\tSeptiembre tiene 30 dias por favor ingrese un dia que corresponda al mes: ");
                    fflush(stdin);
                    scanf("%i", &arregloFecha[validosFecha].diaIda);
                }
                condicionSalida = 0;
                break;
            case 10:
                printf("\tElija un dia entre el 1 y 31: ");
                fflush(stdin);
                scanf("%i", &arregloFecha[validosFecha].diaIda);
                while (arregloFecha[validosFecha].diaIda > 31 || arregloFecha[validosFecha].diaIda <= 0)
                {
                    printf("\tOctubre tiene 31 dias por favor ingrese un dia que corresponda al mes: ");
                    fflush(stdin);
                    scanf("%i", &arregloFecha[validosFecha].diaIda);
                }
                condicionSalida = 0;
                break;
            case 11:
                printf("\tElija un dia entre el 1 y 30: ");
                fflush(stdin);
                scanf("%i", &arregloFecha[validosFecha].diaIda);
                while (arregloFecha[validosFecha].diaIda > 30 || arregloFecha[validosFecha].diaIda <= 0)
                {
                    printf("\tNoviembre tiene 30 dias por favor ingrese un dia que corresponda al mes: ");
                    fflush(stdin);
                    scanf("%i", &arregloFecha[validosFecha].diaIda);
                }
                condicionSalida = 0;
                break;
            case 12:
                printf("\tNo hay pasajes ni de salida ni de vuelta luego del 31 de diciembre!!!!\n");
                printf("\tElija un dia entre el 1 y 31: ");
                fflush(stdin);
                scanf("%i", &arregloFecha[validosFecha].diaIda);
                while (arregloFecha[validosFecha].diaIda > 31 || arregloFecha[validosFecha].diaIda <= 0)
                {
                    printf("\tDiciembre tiene 31 dias por favor ingrese un dia que corresponda al mes: ");
                    fflush(stdin);
                    scanf("%i", &arregloFecha[validosFecha].diaIda);
                }
                condicionSalida = 0;
                break;
            default:
                printf("\tEl mes no existe, por favor ingrese uno que exista (1/12)");
                condicionSalida = 1;
                break;
            }
        }
        while (condicionSalida == 1);

        printf("\tIngrese el numero del mes de vuelta (1/12): ");
        fflush(stdin);
        scanf("%i", &arregloFecha[validosFecha].mesVuelta);
        while (arregloFecha[validosFecha].mesVuelta < arregloFecha[validosFecha].mesIda)
        {
            printf("\tIngrese un mes posterior al de salida: ");
            fflush(stdin);
            scanf("%i", &arregloFecha[validosFecha].mesVuelta);
        }
        while (arregloFecha[validosFecha].mesVuelta > 12 || arregloFecha[validosFecha].mesVuelta <= 0)
        {
            printf("\tEl mes ingresado no existe en el calendario, por favor ingrese otro: ");
            fflush(stdin);
            scanf("%i", &arregloFecha[validosFecha].mesVuelta);
            while (arregloFecha[validosFecha].mesVuelta < arregloFecha[validosFecha].mesIda)
            {
                printf("\tIngrese un mes posterior al de salida: ");
                fflush(stdin);
                scanf("%i", &arregloFecha[validosFecha].mesVuelta);
            }
        }
        controlVuelta = arregloFecha[validosFecha].mesVuelta;
        printf("\tIngrese el dia de vuelta:\n");
        do
        {
            switch(controlVuelta)
            {
            case 1:
                printf("\tElija un dia entre el 1 y el 31: ");
                fflush(stdin);
                scanf("%i", &arregloFecha[validosFecha].diaVuelta);
                if(arregloFecha[validosFecha].mesIda == arregloFecha[validosFecha].mesVuelta)
                {
                    if (arregloFecha[validosFecha].diaIda == 31)
                    {
                        printf("\tFecha maxima ya seleccionada, a continuacion seleccione un mes posterior: ");
                        fflush(stdin);
                        scanf("%i",&arregloFecha[validosFecha].mesVuelta);
                        while (arregloFecha[validosFecha].mesVuelta <= 1 || arregloFecha[validosFecha].mesVuelta > 12)
                        {
                            if (arregloFecha[validosFecha].mesVuelta > 12)
                            {
                                printf("\tEl mes ingresado no existe en el calendario, por favor ingrese otro: ");
                                fflush(stdin);
                                scanf("%i", &arregloFecha[validosFecha].mesVuelta);
                            }
                            else if (arregloFecha[validosFecha].mesVuelta <= 1)
                            {
                                printf("\tFecha maxima ya seleccionada, a continuacion seleccione un mes posterior: ");
                                fflush(stdin);
                                scanf("%i",&arregloFecha[validosFecha].mesVuelta);
                            }
                        }
                        controlVuelta = arregloFecha[validosFecha].mesVuelta;
                        condicionVuelta = 1;
                        break;
                    }
                    if (arregloFecha[validosFecha].diaIda >= arregloFecha[validosFecha].diaVuelta)
                    {
                        while (arregloFecha[validosFecha].diaVuelta > 31 || arregloFecha[validosFecha].diaVuelta <= 0)
                        {
                            printf("\Enero tiene 31 dias por favor ingrese un dia que corresponda al mes: ");
                            fflush(stdin);
                            scanf("%i", &arregloFecha[validosFecha].diaVuelta);
                        }
                        printf("\tPor favor ingrese un dia posterior a la de salida: ");
                        fflush(stdin);
                        scanf("%i", &arregloFecha[validosFecha].diaVuelta);
                    }
                }
                while (arregloFecha[validosFecha].diaVuelta > 31 || arregloFecha[validosFecha].diaVuelta <= 0)
                {
                    printf("\tEnero tiene 31 dias por favor ingrese un dia que corresponda al mes: ");
                    fflush(stdin);
                    scanf("%i", &arregloFecha[validosFecha].diaVuelta);
                    while (arregloFecha[validosFecha].diaIda >= arregloFecha[validosFecha].diaVuelta)
                    {
                        printf("\tEl dia de vuelta es incorrecto, por favor seleccione una fecha posterior a la de salida: ");
                        fflush(stdin);
                        scanf("%i", &arregloFecha[validosFecha].diaVuelta);
                    }
                }
                condicionVuelta = 0;
                break;
            case 2:
                printf("\tElija un dia entre el 1 y 28: ");
                fflush(stdin);
                scanf("%i", &arregloFecha[validosFecha].diaVuelta);
                if(arregloFecha[validosFecha].mesIda == arregloFecha[validosFecha].mesVuelta)
                {
                    if (arregloFecha[validosFecha].diaIda == 28)
                    {
                        printf("\tFecha maxima ya seleccionada, a continuacion seleccione un mes posterior: ");
                        fflush(stdin);
                        scanf("%i",&arregloFecha[validosFecha].mesVuelta);
                        while (arregloFecha[validosFecha].mesVuelta <= 2 || arregloFecha[validosFecha].mesVuelta > 12)
                        {
                            if (arregloFecha[validosFecha].mesVuelta > 12)
                            {
                                printf("\tEl mes ingresado no existe en el calendario, por favor ingrese otro: ");
                                fflush(stdin);
                                scanf("%i", &arregloFecha[validosFecha].mesVuelta);
                            }
                            else if (arregloFecha[validosFecha].mesVuelta <= 2)
                            {
                                printf("\tFecha maxima ya seleccionada, a continuacion seleccione un mes posterior: ");
                                fflush(stdin);
                                scanf("%i",&arregloFecha[validosFecha].mesVuelta);
                            }
                        }
                        controlVuelta = arregloFecha[validosFecha].mesVuelta;
                        condicionVuelta = 1;
                        break;
                    }
                    if (arregloFecha[validosFecha].diaIda >= arregloFecha[validosFecha].diaVuelta)
                    {
                        while (arregloFecha[validosFecha].diaVuelta > 28 || arregloFecha[validosFecha].diaVuelta <= 0)
                        {
                            printf("\tFebrero tiene 28 dias por favor ingrese un dia que corresponda al mes: ");
                            fflush(stdin);
                            scanf("%i", &arregloFecha[validosFecha].diaVuelta);
                        }
                        printf("\tPor favor ingrese un dia posterior a la de salida: ");
                        fflush(stdin);
                        scanf("%i", &arregloFecha[validosFecha].diaVuelta);
                    }
                }
                while (arregloFecha[validosFecha].diaVuelta > 28 || arregloFecha[validosFecha].diaVuelta <= 0)
                {
                    printf("\tFebrero tiene 28 dias por favor ingrese un dia que corresponda al mes: ");
                    fflush(stdin);
                    scanf("%i", &arregloFecha[validosFecha].diaVuelta);
                    while (arregloFecha[validosFecha].diaIda >= arregloFecha[validosFecha].diaVuelta)
                    {
                        printf("\tEl dia de vuelta es incorrecto, por favor seleccione una fecha posterior a la de salida: ");
                        fflush(stdin);
                        scanf("%i", &arregloFecha[validosFecha].diaVuelta);
                    }
                }
                condicionVuelta = 0;
                break;
            case 3:
                printf("\tElija un dia entre el 1 y 31: ");
                fflush(stdin);
                scanf("%i", &arregloFecha[validosFecha].diaVuelta);
                if(arregloFecha[validosFecha].mesIda == arregloFecha[validosFecha].mesVuelta)
                {
                    if (arregloFecha[validosFecha].diaIda == 31)
                    {
                        printf("\tFecha maxima ya seleccionada, a continuacion seleccione un mes posterior: ");
                        fflush(stdin);
                        scanf("%i",&arregloFecha[validosFecha].mesVuelta);
                        while (arregloFecha[validosFecha].mesVuelta <= 3 || arregloFecha[validosFecha].mesVuelta > 12)
                        {
                            if (arregloFecha[validosFecha].mesVuelta > 12)
                            {
                                printf("\tEl mes ingresado no existe en el calendario, por favor ingrese otro: ");
                                fflush(stdin);
                                scanf("%i", &arregloFecha[validosFecha].mesVuelta);
                            }
                            else if (arregloFecha[validosFecha].mesVuelta <= 3)
                            {
                                printf("\tFecha maxima ya seleccionada, a continuacion seleccione un mes posterior: ");
                                fflush(stdin);
                                scanf("%i",&arregloFecha[validosFecha].mesVuelta);
                            }
                        }
                        controlVuelta = arregloFecha[validosFecha].mesVuelta;
                        condicionVuelta = 1;
                        break;
                    }
                    if (arregloFecha[validosFecha].diaIda >= arregloFecha[validosFecha].diaVuelta)
                    {
                        while (arregloFecha[validosFecha].diaVuelta > 31 || arregloFecha[validosFecha].diaVuelta <= 0)
                        {
                            printf("\tMarzo tiene 31 dias por favor ingrese un dia que corresponda al mes: ");
                            fflush(stdin);
                            scanf("%i", &arregloFecha[validosFecha].diaVuelta);
                        }
                        printf("\tPor favor ingrese un dia posterior a la de salida: ");
                        fflush(stdin);
                        scanf("%i", &arregloFecha[validosFecha].diaVuelta);
                    }
                }
                while (arregloFecha[validosFecha].diaVuelta > 31 || arregloFecha[validosFecha].diaVuelta <= 0)
                {
                    printf("\tMarzo tiene 31 dias por favor ingrese un dia que corresponda al mes: ");
                    fflush(stdin);
                    scanf("%i", &arregloFecha[validosFecha].diaVuelta);
                    while (arregloFecha[validosFecha].diaIda >= arregloFecha[validosFecha].diaVuelta)
                    {
                        printf("\tEl dia de vuelta es incorrecto, por favor seleccione una fecha posterior a la de salida: ");
                        fflush(stdin);
                        scanf("%i", &arregloFecha[validosFecha].diaVuelta);
                    }
                }
                condicionVuelta = 0;
                break;
            case 4:
                printf("\tElija un dia entre el 1 y 30: ");
                fflush(stdin);
                scanf("%i", &arregloFecha[validosFecha].diaVuelta);
                if(arregloFecha[validosFecha].mesIda == arregloFecha[validosFecha].mesVuelta)
                {
                    if (arregloFecha[validosFecha].diaIda == 30)
                    {
                        printf("\tFecha maxima ya seleccionada, a continuacion seleccione un mes posterior: ");
                        fflush(stdin);
                        scanf("%i",&arregloFecha[validosFecha].mesVuelta);
                        while (arregloFecha[validosFecha].mesVuelta <= 4 || arregloFecha[validosFecha].mesVuelta > 12)
                        {
                            if (arregloFecha[validosFecha].mesVuelta > 12)
                            {
                                printf("\tEl mes ingresado no existe en el calendario, por favor ingrese otro: ");
                                fflush(stdin);
                                scanf("%i", &arregloFecha[validosFecha].mesVuelta);
                            }
                            else if (arregloFecha[validosFecha].mesVuelta <= 4)
                            {
                                printf("\tFecha maxima ya seleccionada, a continuacion seleccione un mes posterior: ");
                                fflush(stdin);
                                scanf("%i",&arregloFecha[validosFecha].mesVuelta);
                            }
                        }
                        controlVuelta = arregloFecha[validosFecha].mesVuelta;
                        condicionVuelta = 1;
                        break;
                    }
                    if (arregloFecha[validosFecha].diaIda >= arregloFecha[validosFecha].diaVuelta)
                    {
                        while (arregloFecha[validosFecha].diaVuelta > 30 || arregloFecha[validosFecha].diaVuelta <= 0)
                        {
                            printf("\tAbril tiene 30 dias por favor ingrese un dia que corresponda al mes: ");
                            fflush(stdin);
                            scanf("%i", &arregloFecha[validosFecha].diaVuelta);
                        }
                        printf("\tPor favor ingrese un dia posterior a la de salida: ");
                        fflush(stdin);
                        scanf("%i", &arregloFecha[validosFecha].diaVuelta);
                    }
                }
                while (arregloFecha[validosFecha].diaVuelta > 30 || arregloFecha[validosFecha].diaVuelta <= 0)
                {
                    printf("\tAbril tiene 30 dias por favor ingrese un dia que corresponda al mes: ");
                    fflush(stdin);
                    scanf("%i", &arregloFecha[validosFecha].diaVuelta);
                    while (arregloFecha[validosFecha].diaIda >= arregloFecha[validosFecha].diaVuelta)
                    {
                        printf("\tEl dia de vuelta es incorrecto, por favor seleccione una fecha posterior a la de salida: ");
                        fflush(stdin);
                        scanf("%i", &arregloFecha[validosFecha].diaVuelta);
                    }
                }
                condicionVuelta = 0;
                break;
            case 5:
                printf("\tElija un dia entre el 1 y 31: ");
                fflush(stdin);
                scanf("%i", &arregloFecha[validosFecha].diaVuelta);
                if(arregloFecha[validosFecha].mesIda == arregloFecha[validosFecha].mesVuelta)
                {
                    if (arregloFecha[validosFecha].diaIda == 31)
                    {
                        printf("\tFecha maxima ya seleccionada, a continuacion seleccione un mes posterior: ");
                        fflush(stdin);
                        scanf("%i",&arregloFecha[validosFecha].mesVuelta);
                        while (arregloFecha[validosFecha].mesVuelta <= 5 || arregloFecha[validosFecha].mesVuelta > 12)
                        {
                            if (arregloFecha[validosFecha].mesVuelta > 12)
                            {
                                printf("\tEl mes ingresado no existe en el calendario, por favor ingrese otro: ");
                                fflush(stdin);
                                scanf("%i", &arregloFecha[validosFecha].mesVuelta);
                            }
                            else if (arregloFecha[validosFecha].mesVuelta <= 5)
                            {
                                printf("\tFecha maxima ya seleccionada, a continuacion seleccione un mes posterior: ");
                                fflush(stdin);
                                scanf("%i",&arregloFecha[validosFecha].mesVuelta);
                            }
                        }
                        controlVuelta = arregloFecha[validosFecha].mesVuelta;
                        condicionVuelta = 1;
                        break;
                    }
                    while (arregloFecha[validosFecha].diaIda >= arregloFecha[validosFecha].diaVuelta)
                    {
                        while (arregloFecha[validosFecha].diaVuelta > 31 || arregloFecha[validosFecha].diaVuelta <= 0)
                        {
                            printf("\tMayo tiene 31 dias por favor ingrese un dia que corresponda al mes: ");
                            fflush(stdin);
                            scanf("%i", &arregloFecha[validosFecha].diaVuelta);
                        }
                        printf("\tPor favor ingrese un dia posterior a la de salida: ");
                        fflush(stdin);
                        scanf("%i", &arregloFecha[validosFecha].diaVuelta);
                    }
                }
                while (arregloFecha[validosFecha].diaVuelta > 31 || arregloFecha[validosFecha].diaVuelta <= 0)
                {
                    printf("\tMayo tiene 31 dias por favor ingrese un dia que corresponda al mes: ");
                    fflush(stdin);
                    scanf("%i", &arregloFecha[validosFecha].diaVuelta);
                    while (arregloFecha[validosFecha].diaIda >= arregloFecha[validosFecha].diaVuelta)
                    {
                        printf("\tEl dia de vuelta es incorrecto, por favor seleccione una fecha posterior a la de salida: ");
                        fflush(stdin);
                        scanf("%i", &arregloFecha[validosFecha].diaVuelta);
                    }
                }
                condicionVuelta = 0;
                break;
            case 6:
                printf("\tElija un dia entre el 1 y 30: ");
                fflush(stdin);
                scanf("%i", &arregloFecha[validosFecha].diaVuelta);
                if(arregloFecha[validosFecha].mesIda == arregloFecha[validosFecha].mesVuelta)
                {
                    if (arregloFecha[validosFecha].diaIda == 30)
                    {
                        printf("\tFecha maxima ya seleccionada, a continuacion seleccione un mes posterior: ");
                        fflush(stdin);
                        scanf("%i",&arregloFecha[validosFecha].mesVuelta);
                        while (arregloFecha[validosFecha].mesVuelta <= 6 || arregloFecha[validosFecha].mesVuelta > 12)
                        {
                            if (arregloFecha[validosFecha].mesVuelta > 12)
                            {
                                printf("\tEl mes ingresado no existe en el calendario, por favor ingrese otro: ");
                                fflush(stdin);
                                scanf("%i", &arregloFecha[validosFecha].mesVuelta);
                            }
                            else if (arregloFecha[validosFecha].mesVuelta <= 6)
                            {
                                printf("\tFecha maxima ya seleccionada, a continuacion seleccione un mes posterior: ");
                                fflush(stdin);
                                scanf("%i",&arregloFecha[validosFecha].mesVuelta);
                            }
                        }
                        controlVuelta = arregloFecha[validosFecha].mesVuelta;
                        condicionVuelta = 1;
                        break;
                    }
                    if (arregloFecha[validosFecha].diaIda >= arregloFecha[validosFecha].diaVuelta)
                    {
                        while (arregloFecha[validosFecha].diaVuelta > 30 || arregloFecha[validosFecha].diaVuelta <= 0)
                        {
                            printf("\tJunio tiene 30 dias por favor ingrese un dia que corresponda al mes: ");
                            fflush(stdin);
                            scanf("%i", &arregloFecha[validosFecha].diaVuelta);
                        }
                        printf("\tPor favor ingrese un dia posterior a la de salida: ");
                        fflush(stdin);
                        scanf("%i", &arregloFecha[validosFecha].diaVuelta);
                    }
                }
                while (arregloFecha[validosFecha].diaVuelta > 30 || arregloFecha[validosFecha].diaVuelta <= 0)
                {
                    printf("\tJunio tiene 30 dias por favor ingrese un dia que corresponda al mes: ");
                    fflush(stdin);
                    scanf("%i", &arregloFecha[validosFecha].diaVuelta);
                    while (arregloFecha[validosFecha].diaIda >= arregloFecha[validosFecha].diaVuelta)
                    {
                        printf("\tEl dia de vuelta es incorrecto, por favor seleccione una fecha posterior a la de salida: ");
                        fflush(stdin);
                        scanf("%i", &arregloFecha[validosFecha].diaVuelta);
                    }
                }
                condicionVuelta = 0;
                break;
            case 7:
                printf("\tElija un dia entre el 1 y 31: ");
                fflush(stdin);
                scanf("%i", &arregloFecha[validosFecha].diaVuelta);
                if(arregloFecha[validosFecha].mesIda == arregloFecha[validosFecha].mesVuelta)
                {
                    if (arregloFecha[validosFecha].diaIda == 31)
                    {
                        printf("\tFecha maxima ya seleccionada, a continuacion seleccione un mes posterior: ");
                        fflush(stdin);
                        scanf("%i",&arregloFecha[validosFecha].mesVuelta);
                        while (arregloFecha[validosFecha].mesVuelta <= 7 || arregloFecha[validosFecha].mesVuelta > 12)
                        {
                            if (arregloFecha[validosFecha].mesVuelta > 12)
                            {
                                printf("\tEl mes ingresado no existe en el calendario, por favor ingrese otro: ");
                                fflush(stdin);
                                scanf("%i", &arregloFecha[validosFecha].mesVuelta);
                            }
                            else if (arregloFecha[validosFecha].mesVuelta <= 7)
                            {
                                printf("\tFecha maxima ya seleccionada, a continuacion seleccione un mes posterior: ");
                                fflush(stdin);
                                scanf("%i",&arregloFecha[validosFecha].mesVuelta);
                            }
                        }
                        controlVuelta = arregloFecha[validosFecha].mesVuelta;
                        condicionVuelta = 1;
                        break;
                    }
                    if (arregloFecha[validosFecha].diaIda >= arregloFecha[validosFecha].diaVuelta)
                    {
                        while (arregloFecha[validosFecha].diaVuelta > 31 || arregloFecha[validosFecha].diaVuelta <= 0)
                        {
                            printf("\tJulio tiene 31 dias por favor ingrese un dia que corresponda al mes: ");
                            fflush(stdin);
                            scanf("%i", &arregloFecha[validosFecha].diaVuelta);
                        }
                        printf("\tPor favor ingrese un dia posterior a la de salida: ");
                        fflush(stdin);
                        scanf("%i", &arregloFecha[validosFecha].diaVuelta);
                    }
                }
                while (arregloFecha[validosFecha].diaVuelta > 31 || arregloFecha[validosFecha].diaVuelta <= 0)
                {
                    printf("\tJulio tiene 31 dias por favor ingrese un dia que corresponda al mes: ");
                    fflush(stdin);
                    scanf("%i", &arregloFecha[validosFecha].diaVuelta);
                    while (arregloFecha[validosFecha].diaIda >= arregloFecha[validosFecha].diaVuelta)
                    {
                        printf("\tEl dia de vuelta es incorrecto, por favor seleccione una fecha posterior a la de salida: ");
                        fflush(stdin);
                        scanf("%i", &arregloFecha[validosFecha].diaVuelta);
                    }
                }
                condicionVuelta = 0;
                break;
            case 8:
                printf("\tElija un dia entre el 1 y 31: ");
                fflush(stdin);
                scanf("%i", &arregloFecha[validosFecha].diaVuelta);
                if(arregloFecha[validosFecha].mesIda == arregloFecha[validosFecha].mesVuelta)
                {
                    if (arregloFecha[validosFecha].diaIda == 31)
                    {
                        printf("\tFecha maxima ya seleccionada, a continuacion seleccione un mes posterior: ");
                        fflush(stdin);
                        scanf("%i",&arregloFecha[validosFecha].mesVuelta);
                        while (arregloFecha[validosFecha].mesVuelta <= 8 || arregloFecha[validosFecha].mesVuelta > 12)
                        {
                            if (arregloFecha[validosFecha].mesVuelta > 12)
                            {
                                printf("\tEl mes ingresado no existe en el calendario, por favor ingrese otro: ");
                                fflush(stdin);
                                scanf("%i", &arregloFecha[validosFecha].mesVuelta);
                            }
                            else if (arregloFecha[validosFecha].mesVuelta <= 8)
                            {
                                printf("\tFecha maxima ya seleccionada, a continuacion seleccione un mes posterior: ");
                                fflush(stdin);
                                scanf("%i",&arregloFecha[validosFecha].mesVuelta);
                            }
                        }
                        controlVuelta = arregloFecha[validosFecha].mesVuelta;
                        condicionVuelta = 1;
                        break;
                    }
                    if (arregloFecha[validosFecha].diaIda >= arregloFecha[validosFecha].diaVuelta)
                    {
                        while (arregloFecha[validosFecha].diaVuelta > 31 || arregloFecha[validosFecha].diaVuelta <= 0)
                        {
                            printf("\tAgosto tiene 31 dias por favor ingrese un dia que corresponda al mes: ");
                            fflush(stdin);
                            scanf("%i", &arregloFecha[validosFecha].diaVuelta);
                        }
                        printf("\tPor favor ingrese un dia posterior a la de salida: ");
                        fflush(stdin);
                        scanf("%i", &arregloFecha[validosFecha].diaVuelta);
                    }
                }
                while (arregloFecha[validosFecha].diaVuelta > 31 || arregloFecha[validosFecha].diaVuelta <= 0)
                {
                    printf("\tAgosto tiene 31 dias por favor ingrese un dia que corresponda al mes: ");
                    fflush(stdin);
                    scanf("%i", &arregloFecha[validosFecha].diaVuelta);
                    while (arregloFecha[validosFecha].diaIda >= arregloFecha[validosFecha].diaVuelta)
                    {
                        printf("\tEl dia de vuelta es incorrecto, por favor seleccione una fecha posterior a la de salida: ");
                        fflush(stdin);
                        scanf("%i", &arregloFecha[validosFecha].diaVuelta);
                    }
                }
                condicionVuelta = 0;
                break;
            case 9:
                printf("\tElija un dia entre el 1 y 30: ");
                fflush(stdin);
                scanf("%i", &arregloFecha[validosFecha].diaVuelta);
                if(arregloFecha[validosFecha].mesIda == arregloFecha[validosFecha].mesVuelta)
                {
                    if (arregloFecha[validosFecha].diaIda == 30)
                    {
                        printf("\tFecha maxima ya seleccionada, a continuacion seleccione un mes posterior: ");
                        fflush(stdin);
                        scanf("%i",&arregloFecha[validosFecha].mesVuelta);
                        while (arregloFecha[validosFecha].mesVuelta <= 9 || arregloFecha[validosFecha].mesVuelta > 12)
                        {
                            if (arregloFecha[validosFecha].mesVuelta > 12)
                            {
                                printf("\tEl mes ingresado no existe en el calendario, por favor ingrese otro: ");
                                fflush(stdin);
                                scanf("%i", &arregloFecha[validosFecha].mesVuelta);
                            }
                            else if (arregloFecha[validosFecha].mesVuelta <= 9)
                            {
                                printf("\tFecha maxima ya seleccionada, a continuacion seleccione un mes posterior: ");
                                fflush(stdin);
                                scanf("%i",&arregloFecha[validosFecha].mesVuelta);
                            }
                        }
                        controlVuelta = arregloFecha[validosFecha].mesVuelta;
                        condicionVuelta = 1;
                        break;
                    }
                    if (arregloFecha[validosFecha].diaIda >= arregloFecha[validosFecha].diaVuelta)
                    {
                        while (arregloFecha[validosFecha].diaVuelta > 30 || arregloFecha[validosFecha].diaVuelta <= 0)
                        {
                            printf("\tSeptiembre tiene 30 dias por favor ingrese un dia que corresponda al mes: ");
                            fflush(stdin);
                            scanf("%i", &arregloFecha[validosFecha].diaVuelta);
                        }
                        printf("\tPor favor ingrese un dia posterior a la de salida: ");
                        fflush(stdin);
                        scanf("%i", &arregloFecha[validosFecha].diaVuelta);
                    }
                }
                while (arregloFecha[validosFecha].diaVuelta > 30 || arregloFecha[validosFecha].diaVuelta <= 0)
                {
                    printf("\tSeptiembre tiene 30 dias por favor ingrese un dia que corresponda al mes: ");
                    fflush(stdin);
                    scanf("%i", &arregloFecha[validosFecha].diaVuelta);
                    while (arregloFecha[validosFecha].diaIda >= arregloFecha[validosFecha].diaVuelta)
                    {
                        printf("\tEl dia de vuelta es incorrecto, por favor seleccione una fecha posterior a la de salida: ");
                        fflush(stdin);
                        scanf("%i", &arregloFecha[validosFecha].diaVuelta);
                    }
                }
                condicionVuelta = 0;
                break;
            case 10:
                printf("\tElija un dia entre el 1 y 31: ");
                fflush(stdin);
                scanf("%i", &arregloFecha[validosFecha].diaVuelta);
                if(arregloFecha[validosFecha].mesIda == arregloFecha[validosFecha].mesVuelta)
                {
                    if (arregloFecha[validosFecha].diaIda == 31)
                    {
                        printf("\tFecha maxima ya seleccionada, a continuacion seleccione un mes posterior: ");
                        fflush(stdin);
                        scanf("%i",&arregloFecha[validosFecha].mesVuelta);
                        while (arregloFecha[validosFecha].mesVuelta <= 10 || arregloFecha[validosFecha].mesVuelta > 12)
                        {
                            if (arregloFecha[validosFecha].mesVuelta > 12)
                            {
                                printf("\tEl mes ingresado no existe en el calendario, por favor ingrese otro: ");
                                fflush(stdin);
                                scanf("%i", &arregloFecha[validosFecha].mesVuelta);
                            }
                            else if (arregloFecha[validosFecha].mesVuelta <= 10)
                            {
                                printf("\tFecha maxima ya seleccionada, a continuacion seleccione un mes posterior: ");
                                fflush(stdin);
                                scanf("%i",&arregloFecha[validosFecha].mesVuelta);
                            }
                        }
                        controlVuelta = arregloFecha[validosFecha].mesVuelta;
                        condicionVuelta = 1;
                        break;
                    }
                    if (arregloFecha[validosFecha].diaIda >= arregloFecha[validosFecha].diaVuelta)
                    {
                        while (arregloFecha[validosFecha].diaVuelta > 31 || arregloFecha[validosFecha].diaVuelta <= 0)
                        {
                            printf("\tOctubre tiene 30 dias por favor ingrese un dia que corresponda al mes: ");
                            fflush(stdin);
                            scanf("%i", &arregloFecha[validosFecha].diaVuelta);
                        }
                        printf("\tPor favor ingrese un dia posterior a la de salida: ");
                        fflush(stdin);
                        scanf("%i", &arregloFecha[validosFecha].diaVuelta);
                    }
                }
                while (arregloFecha[validosFecha].diaVuelta > 31 || arregloFecha[validosFecha].diaVuelta <= 0)
                {
                    printf("\tOctubre tiene 31 dias por favor ingrese un dia que corresponda al mes: ");
                    fflush(stdin);
                    scanf("%i", &arregloFecha[validosFecha].diaVuelta);
                    while (arregloFecha[validosFecha].diaIda >= arregloFecha[validosFecha].diaVuelta)
                    {
                        printf("\tEl dia de vuelta es incorrecto, por favor seleccione una fecha posterior a la de salida: ");
                        fflush(stdin);
                        scanf("%i", &arregloFecha[validosFecha].diaVuelta);
                    }
                }
                condicionVuelta = 0;
                break;
            case 11:
                printf("\tElija un dia entre el 1 y 30: ");
                fflush(stdin);
                scanf("%i", &arregloFecha[validosFecha].diaVuelta);
                if(arregloFecha[validosFecha].mesIda == arregloFecha[validosFecha].mesVuelta)
                {
                    if (arregloFecha[validosFecha].diaIda == 30)
                    {
                        printf("\tFecha maxima ya seleccionada, a continuacion seleccione un mes posterior: ");
                        fflush(stdin);
                        scanf("%i",&arregloFecha[validosFecha].mesVuelta);
                        while (arregloFecha[validosFecha].mesVuelta <= 11 || arregloFecha[validosFecha].mesVuelta > 12)
                        {
                            if (arregloFecha[validosFecha].mesVuelta > 12)
                            {
                                printf("\tEl mes ingresado no existe en el calendario, por favor ingrese otro: ");
                                fflush(stdin);
                                scanf("%i", &arregloFecha[validosFecha].mesVuelta);
                            }
                            else if (arregloFecha[validosFecha].mesVuelta <= 11)
                            {
                                printf("\tFecha maxima ya seleccionada, a continuacion seleccione un mes posterior: ");
                                fflush(stdin);
                                scanf("%i",&arregloFecha[validosFecha].mesVuelta);
                            }
                        }
                        controlVuelta = arregloFecha[validosFecha].mesVuelta;
                        condicionVuelta = 1;
                        break;
                    }
                    if (arregloFecha[validosFecha].diaIda >= arregloFecha[validosFecha].diaVuelta)
                    {
                        while (arregloFecha[validosFecha].diaVuelta > 30 || arregloFecha[validosFecha].diaVuelta <= 0)
                        {
                            printf("\tNoviembre tiene 30 dias por favor ingrese un dia que corresponda al mes: ");
                            fflush(stdin);
                            scanf("%i", &arregloFecha[validosFecha].diaVuelta);
                        }
                        printf("\tPor favor ingrese un dia posterior a la de salida: ");
                        fflush(stdin);
                        scanf("%i", &arregloFecha[validosFecha].diaVuelta);
                    }
                }
                while (arregloFecha[validosFecha].diaVuelta > 30 || arregloFecha[validosFecha].diaVuelta <= 0)
                {
                    printf("\tNoviembre tiene 30 dias por favor ingrese un dia que corresponda al mes: ");
                    fflush(stdin);
                    scanf("%i", &arregloFecha[validosFecha].diaVuelta);
                    while (arregloFecha[validosFecha].diaIda >= arregloFecha[validosFecha].diaVuelta)
                    {
                        printf("\tEl dia de vuelta es incorrecto, por favor seleccione una fecha posterior a la de salida: ");
                        fflush(stdin);
                        scanf("%i", &arregloFecha[validosFecha].diaVuelta);
                    }
                }
                condicionVuelta = 0;
                break;
            case 12:
                printf("\tElija un dia entre el 1 y 31: ");
                fflush(stdin);
                scanf("%i", &arregloFecha[validosFecha].diaVuelta);
                if(arregloFecha[validosFecha].mesIda == arregloFecha[validosFecha].mesVuelta)
                {
                    while (arregloFecha[validosFecha].diaIda == 31)
                    {
                        printf("\tTe lo avise pero te voy a dar otra oportunidad lucre\n");
                        printf("\tPor favor ingrese un nuevo dia de salida: ");
                        fflush(stdin);
                        scanf("%i", &arregloFecha[validosFecha].diaIda);
                        while (arregloFecha[validosFecha].diaIda > 31 || arregloFecha[validosFecha].diaIda <= 0)
                        {
                            printf("\tDiciembre tiene 31 dias por favor ingrese un dia que corresponda al mes: ");
                            fflush(stdin);
                            scanf("%i", &arregloFecha[validosFecha].diaIda);
                        }
                    }
                    if (arregloFecha[validosFecha].diaIda >= arregloFecha[validosFecha].diaVuelta)
                    {
                        while (arregloFecha[validosFecha].diaVuelta > 31 || arregloFecha[validosFecha].diaVuelta <= 0)
                        {
                            printf("\tDiciembre tiene 31 dias por favor ingrese un dia que corresponda al mes: ");
                            fflush(stdin);
                            scanf("%i", &arregloFecha[validosFecha].diaVuelta);
                        }
                        printf("\tPor favor ingrese un dia posterior a la de salida: ");
                        fflush(stdin);
                        scanf("%i", &arregloFecha[validosFecha].diaVuelta);
                    }
                }
                while (arregloFecha[validosFecha].diaVuelta > 31 || arregloFecha[validosFecha].diaVuelta <= 0)
                {
                    printf("\tDiciembre tiene 31 dias por favor ingrese un dia que corresponda al mes: ");
                    fflush(stdin);
                    scanf("%i", &arregloFecha[validosFecha].diaVuelta);
                    while (arregloFecha[validosFecha].diaIda >= arregloFecha[validosFecha].diaVuelta)
                    {
                        printf("\tEl dia de vuelta es incorrecto, por favor seleccione una fecha posterior a la de salida: ");
                        fflush(stdin);
                        scanf("%i", &arregloFecha[validosFecha].diaVuelta);
                    }
                }
                condicionVuelta = 0;
                break;
            default:
                printf("\tEl mes no existe, por favor ingrese uno que exista (1/12)");
                condicionVuelta = 1;
                break;
            }
        }
        while (condicionVuelta == 1);

        validosFecha++;
    }
    return validosFecha;
}

void mostrarFecha (fecha fechita)
{
    printf("\t--------------------------------------\n");
    printf("\tEstos son sus datos de salida:\n");
    if (fechita.mesIda == 1)
    {
        printf("\tEl dia que eligio de salida del mes de Enero es: %i\n", fechita.diaIda);
    }
    else if (fechita.mesIda == 2)
    {
        printf("\tEl dia que eligio de salida del mes de Febrero es: %i\n", fechita.diaIda);
    }
    else if (fechita.mesIda == 3)
    {
        printf("\tEl dia que eligio de salida del mes de Marzo es: %i\n", fechita.diaIda);
    }
    else if (fechita.mesIda == 4)
    {
        printf("\tEl dia que eligio de salida del mes de Abril es: %i\n", fechita.diaIda);
    }
    else if (fechita.mesIda == 5)
    {
        printf("\tEl dia que eligio de salida del mes de Mayo es: %i\n", fechita.diaIda);
    }
    else if (fechita.mesIda == 6)
    {
        printf("\tEl dia que eligio de salida del mes de Junio es: %i\n", fechita.diaIda);
    }
    else if (fechita.mesIda == 7)
    {
        printf("\tEl dia que eligio de salida del mes de Julio es: %i\n", fechita.diaIda);
    }
    else if (fechita.mesIda == 8)
    {
        printf("\tEl dia que eligio de salida del mes de Agosto es: %i\n", fechita.diaIda);
    }
    else if (fechita.mesIda == 9)
    {
        printf("\tEl dia que eligio de salida del mes de Septiembre es: %i\n", fechita.diaIda);
    }
    else if (fechita.mesIda == 10)
    {
        printf("\tEl dia que eligio de salida del mes de Octubre es: %i\n", fechita.diaIda);
    }
    else if (fechita.mesIda == 11)
    {
        printf("\tEl dia que eligio de salida del mes de Noviembre es: %i\n", fechita.diaIda);
    }
    else if (fechita.mesIda == 12)
    {
        printf("\tEl dia que eligio de salida del mes de Diciembre es: %i\n", fechita.diaIda);
    }
    printf("\t------------------\n");
    printf("\tEstos don sus datos de vuelta:\n");
    if (fechita.mesVuelta == 1)
    {
        printf("\tEl dia que eligio de vuelta del mes de Enero es: %i\n", fechita.diaVuelta);
    }
    else if (fechita.mesVuelta == 2)
    {
        printf("\tEl dia que eligio de vuelta del mes de Febrero es: %i\n", fechita.diaVuelta);
    }
    else if (fechita.mesVuelta == 3)
    {
        printf("\tEl dia que eligio de vuelta del mes de Marzo es: %i\n", fechita.diaVuelta);
    }
    else if (fechita.mesVuelta == 4)
    {
        printf("\tEl dia que eligio de vuelta del mes de Abril es: %i\n", fechita.diaVuelta);
    }
    else if (fechita.mesVuelta == 5)
    {
        printf("\tEl dia que eligio de vuelta del mes de Mayo es: %i\n", fechita.diaVuelta);
    }
    else if (fechita.mesVuelta == 6)
    {
        printf("\tEl dia que eligio de vuelta del mes de Junio es: %i\n", fechita.diaVuelta);
    }
    else if (fechita.mesVuelta == 7)
    {
        printf("\tEl dia que eligio de vuelta del mes de Julio es: %i\n", fechita.diaVuelta);
    }
    else if (fechita.mesVuelta == 8)
    {
        printf("\tEl dia que eligio de vuelta del mes de Agosto es: %i\n", fechita.diaVuelta);
    }
    else if (fechita.mesVuelta == 9)
    {
        printf("\tEl dia que eligio de vuelta del mes de Septiembre es: %i\n", fechita.diaVuelta);
    }
    else if (fechita.mesVuelta == 10)
    {
        printf("\tEl dia que eligio de vuelta del mes de Octubre es: %i\n", fechita.diaVuelta);
    }
    else if (fechita.mesVuelta == 11)
    {
        printf("\tEl dia que eligio de vuelta del mes de Noviembre es: %i\n", fechita.diaVuelta);
    }
    else if (fechita.mesVuelta == 12)
    {
        printf("\tEl dia que eligio de vuelta del mes de Diciembre es: %i\n", fechita.diaVuelta);
    }
    printf("\tSu ID de vuelo es: %i\n", fechita.idVuelo);
    printf("\t--------------------------------------\n");

}

void mostrarArregloFecha (fecha arregloFecha[], int validosFecha)
{
    int i = 0;

    while (i < validosFecha)
    {
        printf("\t--------------------------------------\n");
        mostrarFecha(arregloFecha[i]);
        printf("\t--------------------------------------\n");
        i++;
    }
}

void mostrarFechaSeleccion (fecha arregloFecha[], int validosFecha)
{
    int i = 0;
    while (i < validosFecha)
    {
        printf("\t--------------------------------------\n");
        printf("\tEstos son sus datos de salida:\n");
        mostrarFecha(arregloFecha[i]);
        i++;
        printf("\t--------------------------------------\n");
    }
}

void mostrarArregloDestinos (char arregloDestinoPais[][30], char arregloDestinoCapital[][30])
{
    int i;
    for (i = 0; i < 10; i++)
    {
        printf("\t%i El pais disponible es: %s y su capital es: %s\n", i+1, arregloDestinoPais[i], arregloDestinoCapital[i]);
        printf("\t--------------------------------------\n");
    }
}

void mostrarPreciosEscalas (char arregloDestinoPais[][30], char arregloDestinoCapital[][30])
{
    int flagazoVuelta = 1, decision = 0, seguir = 9;
    do
    {
        do
        {
            printf("\tIndique a que pais desea viajar (Los precios son en USD): ");
            fflush(stdin);
            scanf("%i", &decision);
            printf("\n");
            switch(decision)
            {
            case 1:
                printf("\tAlemania:\n");
                printf("\t--------------------------------------\n");
                printf("\tCon escalas:\n\t(Turista) US$: %i \n\t(Business) US$: %i \n\t(Primera Clase) US$: %i\n", 2500, 4500, 6000);
                printf("\t------------\n");
                printf("\tSin escalas:\n\t(Turista) US$: %i \n\t(Business) US$: %i \n\t(Primera Clase) US$: %i\n", 3000, 5000, 6500);
                printf("\t--------------------------------------\n");
                flagazoVuelta = 0;
                break;
            case 2:
                printf("\tBrasil, se encuentra unicamente sin escalas ya que la distancia con el lugar de origen es corta\n");
                printf("\t--------------------------------------\n");
                printf("\tSin escalas:\n\t(Turista) US$: %i \n\t(Business) US$: %i \n\t(Primera Clase) US$: %i\n", 1200, 1500, 2000);
                printf("\t--------------------------------------\n");
                flagazoVuelta = 0;
                break;
            case 3:
                printf("\tChina: \n");
                printf("\t--------------------------------------\n");
                printf("\tCon escalas:\n\t(Turista) US$: %i \n\t(Business) US$: %i \n\t(Primera Clase) US$: %i\n", 2500, 4500, 6000);
                printf("\t------------\n");
                printf("\tSin escalas:\n\t(Turista) US$: %i \n\t(Business) US$: %i \n\t(Primera Clase) US$: %i\n", 3000, 5000, 6500);
                printf("\t--------------------------------------\n");
                flagazoVuelta = 0;
                break;
            case 4:
                printf("\tFrancia: \n");
                printf("\t--------------------------------------\n");
                printf("\tCon escalas:\n\t(Turista) US$: %i \n\t(Business) US$: %i \n\t(Primera Clase) US$: %i\n", 2500, 4500, 6000);
                printf("\t------------\n");
                printf("\tSin escalas:\n\t(Turista) US$: %i \n\t(Business) US$: %i \n\t(Primera Clase) US$: %i\n", 3000, 5000, 6500);
                printf("\t--------------------------------------\n");
                flagazoVuelta = 0;
                break;
            case 5:
                printf("\tInglaterra: \n");
                printf("\t--------------------------------------\n");
                printf("\tCon escalas:\n\t(Turista) US$: %i \n\t(Business) US$: %i \n\t(Primera Clase) US$: %i\n", 2500, 4500, 6000);
                printf("\t------------\n");
                printf("\tSin escalas:\n\t(Turista) US$: %i \n\t(Business) US$: %i \n\t(Primera Clase) US$: %i\n", 3000, 5000, 6500);
                printf("\t--------------------------------------\n");
                flagazoVuelta = 0;
                break;
            case 6:
                printf("\tItalia: \n");
                printf("\t--------------------------------------\n");
                printf("\tCon escalas:\n\t(Turista) US$: %i \n\t(Business) US$: %i \n\t(Primera Clase) US$: %i\n", 2500, 4500, 6000);
                printf("\t------------\n");
                printf("\tSin escalas:\n\t(Turista) US$: %i \n\t(Business) US$: %i \n\t(Primera Clase) US$: %i\n", 3000, 5000, 6500);
                printf("\t--------------------------------------\n");
                flagazoVuelta = 0;
                break;
            case 7:
                printf("\tJapon: \n");
                printf("\t--------------------------------------\n");
                printf("\tCon escalas:\n\t(Turista) US$: %i \n\t(Business) US$: %i \n\t(Primera Clase) US$: %i\n", 2500, 4500, 6000);
                printf("\t------------\n");
                printf("\tSin escalas:\n\t(Turista) US$: %i \n\t(Business) US$: %i \n\t(Primera Clase) US$: %i\n", 3000, 5000, 6500);
                printf("\t--------------------------------------\n");
                flagazoVuelta = 0;
                break;
            case 8:
                printf("\tNueva Zelanda: \n");
                printf("\t--------------------------------------\n");
                printf("\tCon escalas:\n\t(Turista) US$: %i \n\t(Business) US$: %i \n\t(Primera Clase) US$: %i\n", 2500, 4500, 6000);
                printf("\t------------\n");
                printf("\tSin escalas:\n\t(Turista) US$: %i \n\t(Business) US$: %i \n\t(Primera Clase) US$: %i\n", 3000, 5000, 6500);
                printf("\t--------------------------------------\n");
                flagazoVuelta = 0;
                break;
            case 9:
                printf("\tPortugal: \n");
                printf("\t--------------------------------------\n");
                printf("\tCon escalas:\n\t(Turista) US$: %i \n\t(Business) US$: %i \n\t(Primera Clase) US$: %i\n", 2500, 4500, 6000);
                printf("\t------------\n");
                printf("\tSin escalas:\n\t(Turista) US$: %i \n\t(Business) US$: %i \n\t(Primera Clase) US$: %i\n", 3000, 5000, 6500);
                printf("\t--------------------------------------\n");
                flagazoVuelta = 0;
                break;
            case 10:
                printf("\tTurquia: \n");
                printf("\t--------------------------------------\n");
                printf("\tCon escalas:\n\t(Turista) US$: %i \n\t(Business) US$: %i \n\t(Primera Clase) US$: %i\n", 2500, 4500, 6000);
                printf("\t------------\n");
                printf("\tSin escalas:\n\t(Turista) US$: %i \n\t(Business) US$: %i \n\t(Primera Clase) US$: %i\n", 3000, 5000, 6500);
                printf("\t--------------------------------------\n");
                flagazoVuelta = 0;
                break;
            default:
                printf("\tEl numero que ingreso es incorrecto por favor ingrese el numero correspondiente:\n");
                flagazoVuelta = 1;
                break;
            }
        }
        while(flagazoVuelta == 1);

        printf("\tIngrese 9 si desea ir hacia atras y ver ofertas de otro pais o 0 para salir del menu: ");
        fflush(stdin);
        scanf("%i", &seguir);
        while (seguir != 9 && seguir != 0)
        {
            printf("\tLa opcion es incorrecta, por favor ingrese la opcion nuevamente:\n");
            printf("\tIngrese 9 si desea ir hacia atras y ver ofertas de otro pais o 0 para salir del menu: ");
            fflush(stdin);
            scanf("%i", &seguir);
        }
        if (seguir == 9)
        {
            printf("\n");
            mostrarArregloDestinos(arregloDestinoPais, arregloDestinoCapital);
        }
    }
    while (seguir == 9);
}

void modificarNombreUsuario (char archivoPasajeros[], char archivoFechas[], char nombreNuevo[], char user[])
{
    int pos = 0;
    FILE *archivo;
    FILE *archivo2;
    pasajeros usuario;
    fecha fechita;
    archivo = fopen(archivoPasajeros, "r+b");
    archivo2 = fopen(archivoFechas, "rb");
    if (archivo != NULL)
    {
        while(fread(&usuario, sizeof(pasajeros), 1, archivo) > 0 && fread(&fechita, sizeof(fecha), 1, archivo2) > 0)
        {
            if (strcmp(usuario.nombreYapellido, user) == 0)
            {
                fseek(archivo, sizeof(pasajeros) * (pos-1), SEEK_CUR);
                strcpy(usuario.nombreYapellido, nombreNuevo);
                fwrite(&usuario, sizeof(pasajeros), 1, archivo);
                printf("\tSu nombre de usuario se modifico correctamente!!!\n");
                mostrarPasajeros(usuario);
                if (fechita.idVuelo == usuario.infoVuelo.idVuelo)
                {
                    mostrarFecha(fechita);
                }
                break;
            }
            pos++;
        }
        fclose(archivo);
    }
}

void modificarPinUsuario (char archivoPasajero[], char archivoFechas[], int pinNuevo, int pinUser)
{
    int pos = 0;
    FILE *archivo;
    FILE *archivo2;
    pasajeros usuario;
    fecha fechita;
    archivo = fopen(archivoPasajero, "r+b");
    archivo2 = fopen(archivoFechas, "rb");
    if (archivo != NULL)
    {
        while (fread(&usuario, sizeof(pasajeros), 1, archivo) > 0 && fread(&fechita, sizeof(fechita), 1, archivo2) > 0)
        {
            if (usuario.pin == pinUser)
            {
                fseek(archivo, sizeof(pasajeros) * (pos-1), SEEK_CUR);
                usuario.pin = pinNuevo;
                fwrite(&usuario, sizeof(pasajeros), 1, archivo);
                printf("\tSe modifico el pin de inicio correctamente\n");
                mostrarPasajeros(usuario);
                if (fechita.idVuelo == usuario.infoVuelo.idVuelo)
                {
                    mostrarFecha(fechita);
                }
                break;
            }
            pos++;
        }
        fclose(archivo);
    }
}

void mostrarViaje (vuelos viaje)
{

    printf("\t--------------------------------------\n");
    if (viaje.pais == 1)
    {
        printf("\tEl destino que eligio es: Berlin, Alemania\n");
        printf("\tEl tiempo de llegada es %i horas\n", viaje.tiempoLlegada);
    }
    else if (viaje.pais == 2)
    {
        printf("\tEl destino que eligio es: Brasilia, Brasil\n");
        printf("\tEl tiempo de llegada es %i horas\n", viaje.tiempoLlegada);
    }
    else if (viaje.pais == 3)
    {
        printf("\tEl destino que eligio es: Pekin, China\n");
        printf("\tEl tiempo de llegada es %i horas\n", viaje.tiempoLlegada);
    }
    else if (viaje.pais == 4)
    {
        printf("\tEl destino que eligio es: Paris, Francia\n");
        printf("\tEl tiempo de llegada es %i horas\n", viaje.tiempoLlegada);
    }
    else if (viaje.pais == 5)
    {
        printf("\tEl destino que eligio es: Londres, Inglaterra\n");
        printf("\tEl tiempo de llegada es %i horas\n", viaje.tiempoLlegada);
    }
    else if (viaje.pais == 6)
    {
        printf("\tEl destino que eligio es: Roma, Italia\n");
        printf("\tEl tiempo de llegada es %i horas\n", viaje.tiempoLlegada);
    }
    else if (viaje.pais == 7)
    {
        printf("\tEl destino que eligio es: Tokio, Japon\n");
        printf("\tEl tiempo de llegada es %i horas\n", viaje.tiempoLlegada);
    }
    else if (viaje.pais == 8)
    {
        printf("\tEl destino que eligio es: Wellington, Nueva Zelanda\n");
        printf("\tEl tiempo de llegada es %i horas\n", viaje.tiempoLlegada);
    }
    else if (viaje.pais == 9)
    {
        printf("\tEl destino que eligio es: Lisboa, Portugal\n");
        printf("\tEl tiempo de llegada es %i horas\n", viaje.tiempoLlegada);
    }
    else if (viaje.pais == 10)
    {
        printf("\tEl destino que eligio es: Ankara, Tiurquia\n");
        printf("\tEl tiempo de llegada es %i horas\n", viaje.tiempoLlegada);
    }
    printf("\tId vuelo: %i\n4", viaje.idVuelo);
    printf("\t--------------------------------------\n");
}

void mostrarArchivoVuelos (char archivoVuelos[])
{
    FILE *archivo;
    vuelos viaje;
    archivo = fopen(archivoVuelos, "rb");
    if (archivo != NULL)
    {
        while (fread(&viaje, sizeof(vuelos), 1, archivo) > 0)
        {
            mostrarViaje(viaje);
        }
        fclose(archivo);
    }
    else
    {
        printf("\tEl archivo no se pudo abrir\n");
    }
}

void eliminarRegistro (char archivoPasajeros[], char archivoFecha[], char user[])
{
    int pos = 0;
    FILE *archivo;
    FILE *archivo2;
    pasajeros usuario;
    fecha fechita;
    archivo2 = fopen(archivoFecha, "r+b");
    archivo = fopen(archivoPasajeros, "r+b");
    if (archivo != NULL && archivo2 != NULL)
    {
        while (fread(&usuario, sizeof(pasajeros), 1, archivo) > 0 && fread(&fechita, sizeof(fecha), 1, archivo2) > 0)
        {
            if (strcmp (usuario.nombreYapellido, user) == 0)
            {
                fseek(archivo, sizeof(pasajeros) * (pos-1), SEEK_CUR);
                fseek(archivo2, sizeof(fecha) * (pos-1), SEEK_CUR);
                usuario.activado = 0;
                fechita.activado = 0;
                fwrite(&usuario, sizeof(pasajeros), 1, archivo);
                fwrite(&fechita, sizeof(fecha), 1, archivo2);
                printf("\tSu registro fue eliminado exitosamente!!!!\n");
                break;
            }
            pos++;
        }
        fclose(archivo);
        fclose(archivo2);
    }
}

void mostrarPorUser(char archivoPasajero[], char archivoFecha[], char user[])
{
    FILE *archivo;
    FILE *archivo2;
    fecha fechita;
    pasajeros pasajero;
    archivo = fopen(archivoPasajero, "rb");
    archivo2 = fopen(archivoFecha, "rb");
    if(archivo != NULL && archivo2 != NULL)
    {
        while(fread(&pasajero, sizeof(pasajeros), 1, archivo) > 0 && fread(&fechita, sizeof(fecha), 1, archivo2) > 0)
        {
            if(strcmp(pasajero.nombreYapellido, user) == 0 && fechita.idVuelo == pasajero.infoVuelo.idVuelo)
            {
                mostrarPasajeros(pasajero);
                mostrarFecha(fechita);
            }
        }
        fclose(archivo);
        fclose(archivo2);
    }
}

void mostrarArregloFechazas (fecha arregloSalida[], int validosFecha)
{
    int i = 0;

    while(i<validosFecha)
    {
        mostrarFecha(arregloSalida[i]);
        i++;
    }
}

fecha cargarArchivoFecha (char archivoFechas[], fecha arregloFecha[], int validosFecha, int *validazos)
{
    FILE *archivo;
    int i = 0;
    fecha fechita;
    archivo = fopen(archivoFechas, "ab");
    if (archivo != NULL)
    {
        while (i < validosFecha)
        {
            arregloFecha[i].idVuelo = *validazos;
            fechita = arregloFecha[i];
            fwrite(&arregloFecha[i], sizeof(fecha), 1, archivo);
            i++;
        }
        fclose(archivo);
    }
    return fechita;
}

void mostrarArchivoFechas(char archivoFechas[])
{
    FILE *archivo;
    fecha fechita;
    archivo = fopen(archivoFechas, "rb");
    if (archivo != NULL)
    {
        while (fread(&fechita, sizeof(fecha), 1, archivo) > 0)
        {
            if (fechita.activado == 1)
            {
                mostrarFecha(fechita);
            }
        }
        fclose(archivo);
    }

}

Pila reserva_asientos(Pila *butacas, int *cantidad, int claseVuelo)
{
    int reserva;
    Pila reservados, auxR, auxButacas, auxButacasVuelta, reservaAux;
    inicpila(&reservaAux);
    inicpila(&reservados);
    inicpila(&auxButacas);
    inicpila(&auxButacasVuelta);
    inicpila(&auxR);

    for(int i = 0; i < *cantidad; i++)
    {
        if (claseVuelo == 1)
        {
            do
            {
                printf("\tIngrese que butaca quiere reservar del 1 al 35: ");
                fflush(stdin);
                scanf("%i",&reserva);
                while (reserva > 35 || reserva <= 0)
                {
                    printf("\tButaca incorrecta, por favor ingrese la correspondiente: ");
                    fflush(stdin);
                    scanf("%i", &reserva);
                }
                while(!pilavacia(&reservados))
                {
                    while(tope(&reservados) == reserva)
                    {
                        puts("\tButaca ocupada, por favor ingrese una que este desocupada: ");
                        fflush(stdin);
                        scanf("\t%i",&reserva);
                    }
                    apilar(&reservaAux, desapilar(&reservados));
                }
                while(!pilavacia(&reservaAux))
                {
                    apilar(&reservados, desapilar(&reservaAux));
                }
            }
            while(reserva > 35 || reserva <= 0);
            apilar(&reservados,reserva);
        }
        else if (claseVuelo == 2)
        {
            do
            {
                printf("\tIngrese que butaca quiere reservar del 36 al 45: ");
                fflush(stdin);
                scanf("%i",&reserva);
                while (reserva > 45 || reserva <= 35)
                {
                    printf("\tButaca incorrecta, por favor ingrese la correspondiente: ");
                    fflush(stdin);
                    scanf("%i", &reserva);
                }
                while(!pilavacia(&reservados))
                {
                    while(tope(&reservados) == reserva)
                    {
                        puts("\tButaca ocupada, por favor ingrese una que este desocupada: ");
                        fflush(stdin);
                        scanf("\t%i",&reserva);
                    }
                    apilar(&reservaAux, desapilar(&reservados));
                }
                while(!pilavacia(&reservaAux))
                {
                    apilar(&reservados, desapilar(&reservaAux));
                }
            }
            while(reserva > 45 || reserva <= 35);
            apilar(&reservados,reserva);
        }
        else
        {
            do
            {
                printf("\tIngrese que butaca quiere reservar del 46 al 50: ");
                fflush(stdin);
                scanf("%i",&reserva);
                while (reserva > 50 || reserva <= 45)
                {
                    printf("\tButaca incorrecta, por favor ingrese la correspondiente: ");
                    fflush(stdin);
                    scanf("%i", &reserva);
                }
                while(!pilavacia(&reservados))
                {
                    while(tope(&reservados) == reserva)
                    {
                        puts("\tButaca ocupada, por favor ingrese una que este desocupada: ");
                        fflush(stdin);
                        scanf("\t%i",&reserva);
                    }
                    apilar(&reservaAux, desapilar(&reservados));
                }
                while(!pilavacia(&reservaAux))
                {
                    apilar(&reservados, desapilar(&reservaAux));
                }
            }
            while(reserva > 50 || reserva <= 45);
            apilar(&reservados,reserva);
        }
    }

    while(!pilavacia(&reservados))
    {
        while(!pilavacia(butacas))
        {
            if(tope(butacas) == tope(&reservados))
            {
                apilar(&auxButacas, desapilar(butacas));
            }
            else
            {
                apilar(&auxButacasVuelta, desapilar(butacas));
            }
        }
        apilar(&auxR, desapilar(&reservados));
        while(!pilavacia(&auxButacasVuelta))
        {
            apilar(butacas, desapilar(&auxButacasVuelta));
        }
    }

    while(!pilavacia(&auxR))
    {
        apilar(&reservados, desapilar(&auxR));
    }

    return reservados;
}

void cargaButacas(Pila *butacas)
{
    for(int i = 0; i < 50; i++)
    {
        apilar(butacas,i+1);
    }
}

int pasarPilaArreglo(Pila butacas, int arreglo[], int dimension)
{
    int i = 0;
    while(!pilavacia(&butacas))
    {
        if(i < dimension)
        {
            arreglo[i] = desapilar(&butacas);
            i++;
        }
    }
    return i;
}

void mostrarArregloEntero(int arreglo[], int validos)
{
    for(int i = 0; i < validos; i++)
    {
        printf("[%i] ",arreglo[i]);
    }
}

int buscarMenor(int array[], int pos, int validos)
{
    int menor = array[pos];
    int posmenor = pos;
    int i = pos + 1;
    while(i < validos)
    {
        if(menor > array[i])
        {
            menor = array[i];
            posmenor = i;
        }
        i++;
    }
    return posmenor;
}

void ordenamiento_seleccion(int array[], int validos)
{
    int posmenor;
    int aux;
    int i = 0;
    while(i < validos-1)
    {
        posmenor = buscarMenor(array,i,validos);
        aux = array[posmenor];
        array[posmenor] = array[i];
        array[i] = aux;
        i++;
    }
}
