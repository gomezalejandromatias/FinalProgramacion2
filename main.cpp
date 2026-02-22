#include <iostream>
#include <cstdio>    // FILE, fopen, fread, fwrite, fseek, ftell
#include <cstring>   // strcpy
#include <string>    // std::string

using namespace std;


class Cliente
{
private:
    int _dni;
    char _nombreApellido[50];
    int _localidad;      // 1..150
    int _edad;
    int _genero;         // 1..3
    int _tipoCliente;    // 1..10
    bool _eliminado;

public:
    Cliente()
    {
        _dni = 0;
        strcpy(_nombreApellido, "");
        _localidad = 0;
        _edad = 0;
        _genero = 0;
        _tipoCliente = 0;
        _eliminado = false;
    }

    // GET
    int get_dni()
    {
        return _dni;
    }
    const char* get_nombreApellido()
    {
        return _nombreApellido;
    }
    int get_localidad()
    {
        return _localidad;
    }
    int get_edad()
    {
        return _edad;
    }
    int get_genero()
    {
        return _genero;
    }
    int get_tipoCliente()
    {
        return _tipoCliente;
    }
    bool get_eliminado()
    {
        return _eliminado;
    }

    // SET
    void set_dni(int dni)
    {
        _dni = dni;
    }
    void set_nombreApellido(const char* nombre)
    {
        strcpy(_nombreApellido, nombre);
    }
    void set_localidad(int loc)
    {
        _localidad = loc;
    }
    void set_edad(int edad)
    {
        _edad = edad;
    }
    void set_genero(int genero)
    {
        _genero = genero;
    }
    void set_tipoCliente(int tipo)
    {
        _tipoCliente = tipo;
    }
    void set_eliminado(bool e)
    {
        _eliminado = e;
    }
};

class Fecha
{
public:
    int dia;
    int mes;
    int anio;

    Fecha()
    {
        dia = 1;
        mes = 1;
        anio = 2020;
    }
};

class Venta
{
private:
    int _dniCliente;
    Fecha _fecha;
    int _tipoProducto;   // 1..60
    float _importe;
    bool _eliminado;

public:
    Venta()
    {
        _dniCliente = 0;
        _tipoProducto = 0;
        _importe = 0;
        _eliminado = false;
    }

    // GET
    int get_dniCliente()
    {
        return _dniCliente;
    }
    Fecha get_fecha()
    {
        return _fecha;
    }
    int get_tipoProducto()
    {
        return _tipoProducto;
    }
    float get_importe()
    {
        return _importe;
    }
    bool get_eliminado()
    {
        return _eliminado;
    }

    // SET
    void set_dniCliente(int dni)
    {
        _dniCliente = dni;
    }
    void set_fecha(int d, int m, int a)
    {
        _fecha.dia = d;
        _fecha.mes = m;
        _fecha.anio = a;
    }
    void set_tipoProducto(int t)
    {
        _tipoProducto = t;
    }
    void set_importe(float imp)
    {
        _importe = imp;
    }
    void set_eliminado(bool e)
    {
        _eliminado = e;
    }
};

class clientesarchivo
{
private:
    std::string _nombre_archivo;

public:
    clientesarchivo();

    bool guardar_archivo(Cliente &registro);
    Cliente leer_archivo(int posicion);
    int get_cantidad_archivo();
    bool leer_todos(Cliente vector_archivo[], int cantidad);

    bool modificar(int posicion, Cliente &registro);
    int buscar(int dni);
    bool eliminar(int posicion);
    bool actualizar(Cliente &cliente, int posicion);
};


clientesarchivo::clientesarchivo()
{
    _nombre_archivo = "Clientes.dat";
}

bool clientesarchivo::guardar_archivo(Cliente &registro)
{
    FILE *pfile = fopen(_nombre_archivo.c_str(), "ab");
    if (pfile == nullptr) return false;

    int escrito = fwrite(&registro, sizeof(Cliente), 1, pfile);
    fclose(pfile);

    return (escrito == 1);
}

Cliente clientesarchivo::leer_archivo(int posicion)
{
    FILE *pfile = fopen(_nombre_archivo.c_str(), "rb");
    Cliente registro;

    if (pfile == nullptr) return registro;

    fseek(pfile, sizeof(Cliente) * posicion, SEEK_SET);
    fread(&registro, sizeof(Cliente), 1, pfile);

    fclose(pfile);
    return registro;
}

int clientesarchivo::get_cantidad_archivo()
{
    int total;
    FILE *pfile = fopen(_nombre_archivo.c_str(), "rb");
    if (pfile == nullptr) return 0;

    fseek(pfile, 0, SEEK_END);
    total = ftell(pfile);
    fclose(pfile);

    return total / sizeof(Cliente);
}

bool clientesarchivo::leer_todos(Cliente vector_archivo[], int cantidad)
{
    FILE *pfile = fopen(_nombre_archivo.c_str(), "rb");
    if (pfile == nullptr) return false;

    fseek(pfile, 0, SEEK_END);
    size_t tamanio_archivo = ftell(pfile);
    rewind(pfile);

    size_t registros_disponibles = tamanio_archivo / sizeof(Cliente);
    if ((size_t)cantidad > registros_disponibles)
    {
        cantidad = (int)registros_disponibles;
    }

    size_t leidos = fread(vector_archivo, sizeof(Cliente), cantidad, pfile);
    fclose(pfile);

    return (leidos == (size_t)cantidad);
}

bool clientesarchivo::modificar(int posicion, Cliente &registro)
{
    FILE *pfile = fopen(_nombre_archivo.c_str(), "rb+");
    if (pfile == nullptr) return false;

    fseek(pfile, sizeof(Cliente) * posicion, SEEK_SET);
    bool ok = (fwrite(&registro, sizeof(Cliente), 1, pfile) == 1);

    fclose(pfile);
    return ok;
}

int clientesarchivo::buscar(int dni)
{
    FILE *pfile = fopen(_nombre_archivo.c_str(), "rb");
    Cliente registro;
    int posicion = 0;

    if (pfile == nullptr) return -1;

    while (fread(&registro, sizeof(Cliente), 1, pfile) == 1)
    {
        if (registro.get_dni() == dni) break;
        posicion++;
    }

    fclose(pfile);

    if (registro.get_dni() == dni) return posicion;
    return -1;
}

bool clientesarchivo::eliminar(int posicion)
{
    FILE *pfile = fopen(_nombre_archivo.c_str(), "rb+");
    if (pfile == nullptr) return false;

    Cliente registro = leer_archivo(posicion);
    registro.set_eliminado(true);

    fseek(pfile, sizeof(Cliente) * posicion, SEEK_SET);
    bool ok = (fwrite(&registro, sizeof(Cliente), 1, pfile) == 1);

    fclose(pfile);
    return ok;
}

bool clientesarchivo::actualizar(Cliente &cliente, int posicion)
{
    FILE *pfile = fopen(_nombre_archivo.c_str(), "rb+");
    if (pfile == nullptr) return false;

    fseek(pfile, sizeof(Cliente) * posicion, SEEK_SET);
    bool ok = (fwrite(&cliente, sizeof(Cliente), 1, pfile) == 1);

    fclose(pfile);
    return ok;
}

class ventasarchivo
{
private:
    std::string _nombre_archivo;

public:
    ventasarchivo();

    bool guardar_archivo(Venta &registro);
    Venta leer_archivo(int posicion);
    int get_cantidad_archivo();
    bool leer_todos(Venta vector_archivo[], int cantidad);

    bool modificar(int posicion, Venta &registro);
    int buscar_por_dni(int dni);
    bool eliminar(int posicion);
    bool actualizar(Venta &venta, int posicion);
};


ventasarchivo::ventasarchivo()
{
    _nombre_archivo = "Ventas.dat";
}

bool ventasarchivo::guardar_archivo(Venta &registro)
{
    FILE *pfile = fopen(_nombre_archivo.c_str(), "ab");
    if (pfile == nullptr) return false;

    int escrito = fwrite(&registro, sizeof(Venta), 1, pfile);
    fclose(pfile);

    return (escrito == 1);
}

Venta ventasarchivo::leer_archivo(int posicion)
{
    FILE *pfile = fopen(_nombre_archivo.c_str(), "rb");
    Venta registro;

    if (pfile == nullptr) return registro;

    fseek(pfile, sizeof(Venta) * posicion, SEEK_SET);
    fread(&registro, sizeof(Venta), 1, pfile);

    fclose(pfile);
    return registro;
}

int ventasarchivo::get_cantidad_archivo()
{
    int total;
    FILE *pfile = fopen(_nombre_archivo.c_str(), "rb");
    if (pfile == nullptr) return 0;

    fseek(pfile, 0, SEEK_END);
    total = ftell(pfile);
    fclose(pfile);

    return total / sizeof(Venta);
}

bool ventasarchivo::leer_todos(Venta vector_archivo[], int cantidad)
{
    FILE *pfile = fopen(_nombre_archivo.c_str(), "rb");
    if (pfile == nullptr) return false;

    fseek(pfile, 0, SEEK_END);
    size_t tamanio_archivo = ftell(pfile);
    rewind(pfile);

    size_t registros_disponibles = tamanio_archivo / sizeof(Venta);
    if ((size_t)cantidad > registros_disponibles)
    {
        cantidad = (int)registros_disponibles;
    }

    size_t leidos = fread(vector_archivo, sizeof(Venta), cantidad, pfile);
    fclose(pfile);

    return (leidos == (size_t)cantidad);
}

bool ventasarchivo::modificar(int posicion, Venta &registro)
{
    FILE *pfile = fopen(_nombre_archivo.c_str(), "rb+");
    if (pfile == nullptr) return false;

    fseek(pfile, sizeof(Venta) * posicion, SEEK_SET);
    bool ok = (fwrite(&registro, sizeof(Venta), 1, pfile) == 1);

    fclose(pfile);
    return ok;
}

int ventasarchivo::buscar_por_dni(int dni)
{
    FILE *pfile = fopen(_nombre_archivo.c_str(), "rb");
    Venta registro;
    int posicion = 0;

    if (pfile == nullptr) return -1;

    while (fread(&registro, sizeof(Venta), 1, pfile) == 1)
    {
        if (registro.get_dniCliente() == dni) break;
        posicion++;
    }

    fclose(pfile);

    if (registro.get_dniCliente() == dni) return posicion;
    return -1;
}

bool ventasarchivo::eliminar(int posicion)
{
    FILE *pfile = fopen(_nombre_archivo.c_str(), "rb+");
    if (pfile == nullptr) return false;

    Venta registro = leer_archivo(posicion);
    registro.set_eliminado(true);

    fseek(pfile, sizeof(Venta) * posicion, SEEK_SET);
    bool ok = (fwrite(&registro, sizeof(Venta), 1, pfile) == 1);

    fclose(pfile);
    return ok;
}

bool ventasarchivo::actualizar(Venta &venta, int posicion)
{
    FILE *pfile = fopen(_nombre_archivo.c_str(), "rb+");
    if (pfile == nullptr) return false;

    fseek(pfile, sizeof(Venta) * posicion, SEEK_SET);
    bool ok = (fwrite(&venta, sizeof(Venta), 1, pfile) == 1);

    fclose(pfile);
    return ok;
}

bool existeArchivo(const char* nombre)
{
    FILE* p = fopen(nombre, "rb");
    if (p == nullptr) return false;
    fclose(p);
    return true;
}


void cargarDatosIniciales()
{
    clientesarchivo ac;
    ventasarchivo av;

    // --- CLIENTES ---
    if (!existeArchivo("Clientes.dat"))
    {
        Cliente c;

        c.set_dni(40111222);
        c.set_nombreApellido("Matias Gomez");
        c.set_localidad(10);
        c.set_edad(25);
        c.set_genero(1);
        c.set_tipoCliente(3);
        ac.guardar_archivo(c);

        c.set_dni(38999888);
        c.set_nombreApellido("Ana Perez");
        c.set_localidad(22);
        c.set_edad(31);
        c.set_genero(2);
        c.set_tipoCliente(1);
        ac.guardar_archivo(c);

        c.set_dni(35555444);
        c.set_nombreApellido("Juan Lopez");
        c.set_localidad(7);
        c.set_edad(40);
        c.set_genero(1);
        c.set_tipoCliente(5);
        ac.guardar_archivo(c);
    }

    // --- VENTAS ---
    if (!existeArchivo("Ventas.dat"))
    {
        Venta v;

        // desde 2020 en adelante (como dice el enunciado)
        v.set_dniCliente(40111222);
        v.set_fecha(10, 3, 2020);
        v.set_tipoProducto(12);
        v.set_importe(15000);
        av.guardar_archivo(v);

        v.set_dniCliente(40111222);
        v.set_fecha(5, 6, 2021);
        v.set_tipoProducto(3);
        v.set_importe(8000);
        av.guardar_archivo(v);

        v.set_dniCliente(38999888);
        v.set_fecha(20, 9, 2022);
        v.set_tipoProducto(55);
        v.set_importe(25000);
        av.guardar_archivo(v);

        v.set_dniCliente(35555444);
        v.set_fecha(1, 2, 2023);
        v.set_tipoProducto(8);
        v.set_importe(12000);
        av.guardar_archivo(v);
    }
}

class ClienteFrecuente
{


private:
    int Dni;
    char Nombre [30];
    int CantidadVnetas;


public:

    ClienteFrecuente() {};

    void setDni(int dni)
    {
        _dni = dni;
    }

    void setNombre(const char* nombre)
    {
        strcpy(_nombre, nombre);
    }

    void setCantidadVentas(int cantidad)
    {
        _cantidadVentas = cantidad;
    }

    // ---- GET ----
    int getDni()
    {
        return _dni;
    }

    const char* getNombre()
    {
        return _nombre;
    }

    int getCantidadVentas()
    {
        return _cantidadVentas;
    }

};
class ClienteFrecuenteArchivo{

    private:
    std::string _nombre_archivo;

public:
      ClienteFrecuenteArchivo();

    bool guardar_archivo(Venta &registro);


};

bool ClienteFrecuenteArchivo::guardar_archivo(ClienteFrecuente registro){


  FILE *pfile = fopen(_nombre_archivo.c_str(), "ab");
    if (pfile == nullptr) return false;

    int escrito = fwrite(&registro, sizeof(ClienteFrecuente), 1, pfile);
    fclose(pfile);

    return (escrito == 1);



}
ClienteFrecuenteArchivo::ClienteFrecuenteArchivo(){


 _nombre_archivo = "ClientesFrecuentes.dat";


}




int main()
{

/*
    int opcion;

    do
    {
        cout << "\n--- MENU ---\n";
        cout << "1) Alta\n";
        cout << "2) Modificar nombre\n";
        cout << "3) Listar\n";
        cout << "0) Salir\n";
        cout << "Opcion: ";
        cin >> opcion;

        switch (opcion)
        {
        case 1:
            // llamar a funcion alta();
            break;
        case 2:
            // llamar a funcion modificar();
            break;
        case 3:
            // llamar a funcion listar();
            break;
        case 0:
            cout << "Fin del programa\n";
            break;
        default:
            cout << "Opcion invalida\n";
        }

    }
    while (opcion != 0);


   // a) Generar un archivo nuevo llamado ClientesFrecuentes.dat con los clientes que hayan realizado más de 10 ventas.


   Venta v;
   ClienteFrecuenteArchivo cfa;
   clientesarchivo ca;
   ventasarchivo va;


   int cliente = ca.get_cantidad_archivo();
   int venta = va.get_cantidad_archivo();

   Cliente* VectorCliente = new Cliente [cliente];
   int* VectorContador = new int [venta];
   float CantidadTotal=0;

   ///guardo todos los clientes
   for(int i=0;i<cliente;i++){

       VectorCliente[i]= ca.leer_archivo(i);

           }
           ///recorro las ventas
           for(int i=0;i<venta;i++){

             v=va.leer_archivo(i);
             for(int j=0;j<cliente;j++){
             if(VectorCliente[j].get_dni()==v.get_dniCliente()){


                VectorContador[i]++;

                 break;
             }


             }



           }


           ///cuento si son mas de 10 las compras y guardo
           for(int i=0;i<venta;i++){


               if(VectorContador[i]>10){


                 ClienteFrecuente cf;

                 cf.setDni(VectorCliente[j].get_dni());
                 cf.setNombre(VectorCliente[j].get_nombreApellido());
                 cf.setCantidadVentas(VectorContador[j]);

                 cfa.guardar_archivo(cf);


               }


           }

           delete [] VectorCliente;
           delete [] VectorContador;


///b) Listar la cantidad de clientes de cada tipo (1 a 10)

     clientesarchivo archivo;
     Cliente registro;
     int cantidad = archivo.get_cantidad_archivo();
     int vectorcliente [10]{}=0;



   for(int i=0;i<cantidad;i++){

       registro = archivo.leer_archivo(i);

        if(registro.get_tipoCliente()>=1 && registro.get_tipoCliente<=10){


            vectorcliente[registro.get_tipoCliente()-1]++;

        }


   }

   for(int i=0;i<10;i++){


        cout<<"cliente tipo"<<i + 1<<endl;
        cout<<vectorcliente[i]<<end;

        ///asi sucesivamente con los 10


   }
*/
/*
  //metodo cargar
    void cargar() {
        cout << "ID: ";
        cin >> _id;

        cout << "Nombre: ";
        cin >> _nombre;

        cout << "Apellido: ";
        cin >> _apellido;

        cout << "Categoria: ";
        cin >> _categoria;

        _activo = true;
    }

        ArchivoSocio archivo;
    Socio socio;

    socio.cargar();

    if (archivo.agregarRegistro(socio)) {
        cout << "Socio guardado correctamente." << endl;
    }
    else {
        cout << "Error al guardar el socio." << endl;
    } */

 /*   ///metodo modificar
        ArchivoSocio archivo;
    int id;

    cout << "Ingrese ID del socio a modificar: ";
    cin >> id;

    int pos = archivo.buscarPorID(id);

    if (pos == -1) {
        cout << "Socio no encontrado." << endl;
        return;
    }

    Socio reg = archivo.leerRegistro(pos);

    char nuevaCat[20];
    cout << "Nueva categoria: ";
    cin >> nuevaCat;

    reg.setCategoria(nuevaCat);

    if (archivo.modificarRegistro(reg, pos)) {
        cout << "Categoria modificada correctamente." << endl;
    }
    else {
        cout << "Error al modificar." << endl;
    }

   */
   ///eliminar
   /*    ArchivoSocio archivo;
    int id;

    cout << "Ingrese ID del socio a eliminar: ";
    cin >> id;

    int pos = archivo.buscarPorID(id);

    if (pos == -1) {
        cout << "Socio no encontrado." << endl;
        return;
    }

    Socio reg = archivo.leerRegistro(pos);

    reg.setActivo(false);   // 🔴 Marcamos como eliminado

    if (archivo.modificarRegistro(reg, pos)) {
        cout << "Socio eliminado correctamente." << endl;
    }
    else {
        cout << "Error al eliminar." << endl;
    }*/


    return 0;
}
