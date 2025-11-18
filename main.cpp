#include <iostream>
#include <cmath>
using namespace std;

int main(){

    int rpm, caras, pistXCara, secXPista, inicio, peticion;
    float pasoC, searchTime, seekTime, accesTime;

    cout << "Ingrese las rpm del disco: ";
    cin >> rpm;

    cout << "Ingrese las caras del disco: ";
    cin >> caras;

    cout << "Ingrese las pistas por cara: ";
    cin >> pistXCara;

    cout << "Ingrese los sectores por pista: ";
    cin >> secXPista;

    cout << "Ingrese el paso de cilindro (en ms): ";
    cin >> pasoC;

    cout << "Punto actual: ";
    cin >> inicio;

    cout << "Peticion: ";
    cin >> peticion;

    cout << "----------------------------------" << endl;
    cout << "Resultados: " << endl << endl;

    int sectoresXCilin = caras * secXPista;

    cout << "Sectores por cilindro: " << sectoresXCilin << endl;

    int sectorInicial, cilindroInicial, sectorPeticion, cilindroPeticion;

    sectorInicial = inicio % sectoresXCilin;
    cilindroInicial = inicio / sectoresXCilin;
    sectorPeticion = peticion % sectoresXCilin;
    cilindroPeticion = peticion / sectoresXCilin;

    cout << "Cilindro inicial: "<< cilindroInicial << endl;
    cout << "Cilindro Peticion: "<< cilindroPeticion << endl;

    int cilindrosARecorrer;


    if(cilindroPeticion > cilindroInicial){
        cilindrosARecorrer = cilindroPeticion - cilindroInicial;
    }else{
        cilindrosARecorrer = cilindroInicial - cilindroPeticion;
    }

    seekTime = cilindrosARecorrer * pasoC;

    cout << "Seek time: " << seekTime << "ms"<<endl;

    float unaVueltaEnMs = 60000/float(rpm);
    unaVueltaEnMs = trunc(unaVueltaEnMs * 100.0f) / 100.0f;
    cout << "Ms x vuelta: "<< unaVueltaEnMs << "ms" << endl;

    float restoDesplazamientoDuranteST = fmodf((seekTime * secXPista), unaVueltaEnMs);

    int desplazamientoDuranteST;

    // redondeamos porque no puede dar con coma, son sectores fisicos.
    if(restoDesplazamientoDuranteST != 0){
        desplazamientoDuranteST = ((seekTime * secXPista)/unaVueltaEnMs) +1;
    }else{
        desplazamientoDuranteST = ((seekTime * secXPista)/unaVueltaEnMs);
    }

    cout << "Desplazamiento durante ST: " << desplazamientoDuranteST << " sectores"<< endl;

    // homologacion de sector inicial
    int nuevoInicio = (sectorInicial + desplazamientoDuranteST)%secXPista;

    cout << "Nuevo inicio: " << nuevoInicio << endl;

    //Si sectorPeticion > sectXPista entonces también hay que homologarlo
    int nuevoDestino;

    if(sectorPeticion > secXPista){
        nuevoDestino = sectorPeticion % secXPista;
    }else{
        nuevoDestino = sectorPeticion;
    }

    cout << "Nuevo destino: " << nuevoDestino << endl;

    int nuevoDesplazamiento;

    // Es necesario verificar si hay que dar toda una vuelta para llegar al destino o no
    if(nuevoDestino < nuevoInicio){
        nuevoDesplazamiento = (secXPista - nuevoInicio) + nuevoDestino;
    }else{
        nuevoDesplazamiento = nuevoDestino - nuevoInicio;
    }

    cout << "Nuevo desplazamiento: " << nuevoDesplazamiento << endl;

    float unSectorEnMs = unaVueltaEnMs/secXPista;
    // truncamiento para utilizar solo dos decimales
    unSectorEnMs = trunc(unSectorEnMs * 100.0f) / 100.0f;

    cout << "Un sector en " << unSectorEnMs << "ms" << endl;

    searchTime = nuevoDesplazamiento * unSectorEnMs;

    cout << "Search time: " << searchTime << "ms" << endl;

    accesTime = seekTime + searchTime;

    cout << "Access time: " << accesTime << "ms" << endl;

    return 0;
}
