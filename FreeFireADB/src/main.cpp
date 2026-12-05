#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "adb_manager.hpp"
#include <iostream>
#include <limits>
#include <cctype>
int main(){SetConsoleTitleA("FreeFireADB - Emulator Manager");using namespace ff;
 std::cout<<"==============================================\n  FREE FIRE ADB MANAGER - DETECCION AUTOMATICA\n==============================================\n\n";
 std::cout<<"ADB: "<<AdbManager::executable()<<"\n";if(!AdbManager::available()){std::cout<<"ADB no disponible. Instala BlueStacks o Android Platform Tools.\nENTER para salir...";std::cin.get();return 1;}
 AdbManager::run("start-server",10000);auto initial=AdbManager::devices();if(initial.empty()){std::cout<<"No hay dispositivos listados. Probando endpoints locales habituales...\n";for(auto&s:AdbManager::autoConnect())std::cout<<"  "<<s<<"\n";}
 for(;;){auto list=AdbManager::devices();std::cout<<"\nDispositivos ADB:\n";if(list.empty())std::cout<<"  Ninguno. Abre el emulador y habilita ADB.\n";
 for(size_t i=0;i<list.size();++i)std::cout<<"  "<<i+1<<") "<<list[i].serial<<" ["<<list[i].state<<"]"<<list[i].details<<"\n";
 std::cout<<"\n[R] Actualizar/conectar [I] Informacion [F] Abrir Free Fire [Q] Salir\n> ";char a{};std::cin>>a;a=static_cast<char>(std::toupper(static_cast<unsigned char>(a)));if(a=='Q')break;if(a=='R'){auto tries=AdbManager::autoConnect();for(auto&t:tries)std::cout<<t<<"\n";continue;}if(a!='I'&&a!='F')continue;if(list.empty()){std::cout<<"No hay dispositivos. Pulsa R despues de abrir el emulador.\n";continue;}
 std::cout<<"Numero de dispositivo (1-"<<list.size()<<"): ";size_t n{};if(!(std::cin>>n)){std::cin.clear();std::cin.ignore((std::numeric_limits<std::streamsize>::max)(),'\n');continue;}if(n<1||n>list.size())continue;const auto&d=list[n-1];if(d.state!="device"){std::cout<<"Dispositivo no listo: "<<d.state<<"\n";continue;}
 if(a=='I'){std::cout<<"Modelo: "<<AdbManager::runOn(d.serial,"shell getprop ro.product.model");std::cout<<"Android: "<<AdbManager::runOn(d.serial,"shell getprop ro.build.version.release");std::cout<<"ABI: "<<AdbManager::runOn(d.serial,"shell getprop ro.product.cpu.abi");}
 else {std::cout<<"Comprobando paquete e iniciando Free Fire...\n";if(AdbManager::launchFreeFire(d.serial))std::cout<<"Solicitud de inicio enviada.\n";else std::cout<<"No se pudo iniciar: verifica que Free Fire este instalado y que el paquete sea correcto.\n";}
 }
 return 0;
}
