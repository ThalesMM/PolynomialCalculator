#include <iostream>
#include <windows.h>
#include <cmath>
#include <fstream>
#include <string>

/*

    Aluno : Thales Marques Medeiros

    Matrícula : 20220005164

*/


class Poly{

    private:
        int  grau;

        double *a;

    public:

        /// Construtores

        Poly(); // Padrão

        Poly(const Poly &); // Cópia

        Poly(Poly &&); // movimento

        Poly(int grau); // Parâmetro

        void recriar (int n_grau);

        bool empty () const ;

        bool isZero ()const ;

        int getGrau () const { return grau; }

        double getCoef(int pos);

        double getValor(double);

        void setCoef (int indice, double valor);

        bool salvar (std :: string nome);

        bool ler (std :: string nome);

        /// Operadores

        Poly operator = (const Poly&); // por cópia

        Poly& operator = (Poly &&p); // por movimento

        Poly operator + (Poly&);

        Poly operator - (Poly&);

        Poly operator - ();

        Poly operator * (Poly&);

        Poly operator * (double);

        Poly operator / ( Poly&);

        Poly operator % ( Poly&);

        double operator[](int n);

        double operator() (double x);

        ~Poly ();

};



std :: istream & operator >> (std :: istream & os , Poly & p);

std :: ostream & operator << (std :: ostream &, Poly &);
