#pragma once
#include <iostream> 
#include <string>
#include "Produto.h"
 
using namespace std; 
class Bolo : public Produto { //herda da superclasse Produto 
    
    private: 
        string SaborBolo;
        double PesoBolo; 
    
    public: 
        Bolo() {}
        //bolo adiciona mais duas características (estados (?) duvida) 
        
        Bolo(string n, float p, int q, Categoria c, string s, double pe) : Produto(n, p, q, c){
            SaborBolo = s; 
            PesoBolo = pe;
        } 
        
        void setSaborBolo(string s) {
            SaborBolo = s; 
        }
        
        void setPesoBolo(double pe) {
            PesoBolo = pe; 
        }
        string getSaborBolo() {
            return SaborBolo;
        }
        double getPesoBolo() { 
            return PesoBolo;
        }

        void exibir() override{
        Produto::exibir(); 
        cout << "Sabor: " << SaborBolo << endl; 
        cout << "Peso: " << PesoBolo << " kg" << endl;  
        }
        
        string getTipo() override {
            return "Bolo"; 
        }

        void salvarDados(ofstream& arq) override{
            Produto::salvarDados(arq);
            arq << SaborBolo << ";" << PesoBolo << endl;
        }
};