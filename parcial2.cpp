#include <iostream>
#include <fstream>
#include <iomanip>
#include <string>
using namespace std;

void mostrarMenu(){
	cout<<"Desarrollado por: Emily de Leon"<<endl;
	cout<<"9941-25-13659"<<endl;
	cout<<"\n";
    cout<<"\n---------------------------------------\n";
    cout<<"     Control de ventas semanales\n";
    cout<<"---------------------------------------\n";
    cout<<"1. Registrar venta\n";
    cout<<"2. Mostrar reporte semanal\n";
    cout<<"3. Vaciar registros\n";
    cout<<"4. Salir\n";
    cout << "Seleccione una opcion: ";
}

void registrarVenta(){
    ofstream archivo("ventas.txt", ios::app);
    string producto, metodoPago;
    double valor;
    int opcion;

    cin.ignore();

    cout<<"\nIngrese nombre del producto: ";
    getline(cin, producto);

    cout<<"Ingrese valor de la venta: Q";
    cin>>valor;

    cout<<"\nMetodo de pago:\n";
    cout<<"1. Efectivo\n";
    cout<<"2. Tarjeta\n";
    cout<<"3. Transferencia\n";
    cout<<"4. Deposito\n";
    cout<<"Seleccione opcion: ";
    cin >> opcion;

    switch(opcion){
        case 1:
		metodoPago="Efectivo"; break;
        case 2:
		metodoPago="Tarjeta"; break;
        case 3:
		metodoPago="Transferencia"; break;
        case 4:
		metodoPago="Deposito"; break;
    }
    archivo<<producto<< "|"<< valor<< "|"<< metodoPago<<endl;
    archivo.close();

    cout << "\nDatos guardados\n";
}

void mostrarReporte(){
    ifstream archivo("ventas.txt");

    string producto, metodoPago;
    double valor;
    int totalVentas=0;
    double totalDinero=0;

    int efectivo= 0, tarjeta=0, transferencia=0, deposito=0;

    cout<<"\n-----------------------------------------------\n";
    cout<<"           Reporte ventas semanales\n";
    cout<<"-----------------------------------------------\n";
    cout<<left<<setw(20)<<"Producto"<<setw(12)<<"Valor"<<setw(18)<<"Pago"<<endl;
    cout << "-----------------------------------------------\n";

    while(getline(archivo, producto,'|')){
        archivo >> valor;
        archivo.ignore();
        getline(archivo, metodoPago);

        cout << left << setw(20) << producto
             << "Q" << setw(11) << fixed << setprecision(2) << valor
             << setw(18) << metodoPago << endl;

        totalVentas++;
        totalDinero+=valor;

        if(metodoPago=="Efectivo")
            efectivo++;
        else if(metodoPago=="Tarjeta")
            tarjeta++;
        else if(metodoPago=="Transferencia")
            transferencia++;
        else if(metodoPago=="Deposito")
            deposito++;
    }

    if (totalVentas== 0){
        cout<<"No hay registros\n";
    }else{
        cout<<"-----------------------------------------------\n";
        cout<<"Total ventas: "<< totalVentas<< endl;
        cout<<"Total semanal: Q"<<fixed<<setprecision(2)<<totalDinero<<endl;
        cout<<"\nMetodos de pago\n";
        cout<<"Efectivo:      "<<efectivo<<endl;
        cout<<"Tarjeta:       "<<tarjeta<<endl;
        cout<<"Transferencia: "<<transferencia<<endl;
        cout<<"Deposito:      "<<deposito<<endl;
    }
    cout<<"-----------------------------------------------\n";
    archivo.close();
}

void vaciarRegistros(){
        ofstream archivo("ventas.txt");
        archivo.close();
        cout << "\nSe eliminaron todos los registros\n";
}

int main(){
    int opcion;

    do{
        mostrarMenu();
        cin>>opcion;

        switch(opcion){
            case 1:
                registrarVenta(); break;
            case 2:
                mostrarReporte(); break;
            case 3:
                vaciarRegistros(); break;
            case 4:
                cout << "\nGracias por usar\n"; break;
            default:
                cout << "\nOpcion invalida.\n";
        }
    } while(opcion!=4);

    return 0;
}
