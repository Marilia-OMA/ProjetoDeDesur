#pragma once
#include <iostream>
#include <string>
#include "Produto.h"

using namespace std;

class Doce : public Produto {
    private:
        string TipoDeDoce;
        bool IfDiet; // se o doce é diet ou não
    public:
        Doce() {}

        Doce(string n, float p, int q, Categoria c, string t, bool d) : Produto(n, p, q, c)
        {
            TipoDeDoce = t;
            IfDiet = d;
        }

        void setTipoDeDoce(string t) {
            TipoDeDoce = t;
        }

        void setIfDiet(bool d) {
            IfDiet = d;
        }

        string getTipoDeDoce() {
            return TipoDeDoce;
        }

        bool getIfDiet() {
            return IfDiet;
        }

        void exibir() override {
            Produto::exibir();

            cout << "Tipo de doce: " << TipoDeDoce << endl;
            if(IfDiet)
                cout << "Diet: Sim" << endl;
            else
                cout << "Diet: Nao" << endl;
        }

        string getTipo() override {
            return "Doce";
        }

        void salvarDados(ofstream& arq) override {
            Produto::salvarDados(arq);
            arq << IfDiet << ";" << TipoDeDoce << endl; 
        }
    };