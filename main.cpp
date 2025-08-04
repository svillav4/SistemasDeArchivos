#include <iostream>
#include <fstream>
#include <filesystem>
#include <string>
#include <sstream>
#include <limits>

using namespace std;
namespace fs = filesystem;

fs::path current_path = fs::current_path();

void ls() {
    cout << "Contenido de " << current_path << ":\n";
    for (const auto& entry : fs::directory_iterator(current_path)) {
        cout << (fs::is_directory(entry) ? "[DIR]  " : "[FILE] ")
             << entry.path().filename().string() << endl;
    }
}

void cd(const string& dir) {
    fs::path new_path = current_path / dir;
    if (dir == "..") {
        current_path = current_path.parent_path();
    } else if (fs::exists(new_path) && fs::is_directory(new_path)) {
        current_path = fs::canonical(new_path);
    } else {
        cerr << "Directorio no encontrado.\n";
    }
}

void mkdir(const string& dir) {
    fs::path new_dir = current_path / dir;
    if (fs::create_directory(new_dir)) {
        cout << "Directorio creado: " << new_dir << endl;
    } else {
        cerr << "No se pudo crear el directorio.\n";
    }
}

void rmdir(const string& dir) {
    fs::path target = current_path / dir;
    if (fs::exists(target) && fs::is_directory(target)) {
        fs::remove_all(target);
        cout << "Directorio eliminado: " << target << endl;
    } else {
        cerr << "El directorio no existe.\n";
    }
}

void mkfile(const string& file) {
    fs::path new_file = current_path / file;
    ofstream archivo(new_file);
    if (archivo) {
        cout << "Archivo creado: " << new_file << endl;
    } else {
        cerr << "No se pudo crear el archivo.\n";
    }
}

void rmfile(const string& file) {
    fs::path target = current_path / file;
    if (fs::exists(target) && fs::is_regular_file(target)) {
        fs::remove(target);
        cout << "Archivo eliminado: " << target << endl;
    } else {
        cerr << "El archivo no existe.\n";
    }
}

void read(const string& file) {
    fs::path target = current_path / file;
    ifstream archivo(target);
    if (!archivo) {
        cerr << "No se pudo abrir el archivo.\n";
        return;
    }
    string linea;
    while (getline(archivo, linea)) {
        cout << linea << endl;
    }
}

void write(const string& file) {
    fs::path target = current_path / file;
    ofstream archivo(target, ios::app);
    if (!archivo) {
        cerr << "No se pudo abrir el archivo para escribir.\n";
        return;
    }
    cout << "Escriba el contenido (finalice con una línea vacía):\n";
    string linea;
    while (true) {
        getline(cin, linea);
        if (linea.empty()) break;
        archivo << linea << endl;
    }
    cout << "Contenido guardado.\n";
}

void info(const string& file) {
    fs::path target = current_path / file;
    if (!fs::exists(target)) {
        cerr << "El archivo/directorio no existe.\n";
        return;
    }
    cout << "Información de: " << target << endl;
    if (fs::is_directory(target)) {
        cout << "Tipo: Directorio\n";
    } else if (fs::is_regular_file(target)) {
        cout << "Tipo: Archivo regular\n";
        cout << "Tamaño: " << fs::file_size(target) << " bytes\n";
    } else {
        cout << "Tipo: Otro\n";
    }
}

int main() {
    string input;
    cout << "=== Mini Sistema de Archivos ===\n";
    cout << "Escriba 'exit' para salir.\n";

    while (true) {
        cout << current_path << " $ ";
        getline(cin, input);
        if (input.empty()) continue;

        stringstream ss(input);
        string cmd, arg;
        ss >> cmd;
        ss >> arg;

        if (cmd == "exit") break;
        else if (cmd == "ls") ls();
        else if (cmd == "cd") cd(arg);
        else if (cmd == "mkdir") mkdir(arg);
        else if (cmd == "rmdir") rmdir(arg);
        else if (cmd == "mkfile") mkfile(arg);
        else if (cmd == "rmfile") rmfile(arg);
        else if (cmd == "read") read(arg);
        else if (cmd == "write") write(arg);
        else if (cmd == "info") info(arg);
        else cout << "Comando no reconocido.\n";
    }

    return 0;
}