#include <iostream>
#include <windows.h>
#include <cmath>
#include <fstream>
#include <string>
#include "Poly.h"

/*

    Aluno : Thales Marques Medeiros

    Matrícula : 20220005164

*/

Poly :: Poly(const Poly &p) : grau(p.grau)
{

    (grau>=0)? a  = new double [grau+1] : a = nullptr;

    if(grau>=0){

        for (int i = 0; i<=grau; i++){ a[i] = p.a[i]; }

    }

}

Poly :: Poly(Poly &&p) : grau(-1), a (nullptr) // definindo um polinômio nulo.
{

    grau = p.grau;

    a = p.a;

    p.a = nullptr;

    p.grau = -1;


}

Poly :: Poly() {

    grau = -1;

    a = nullptr;

}

Poly :: Poly(int grau){

    if (grau<0){

        grau = -1;

        a = nullptr;

    }else if(grau == 0){

        a = new double [grau + 1];

        a[0] = 0;

        Poly :: grau = grau;

    }else{

        a = new double [grau + 1];
        Poly :: grau = grau;

        for (int i =0; i<=grau; i++){

            (i==grau)? a[i] = 1 : a[i] = 0;

        }

    }

}

void Poly :: recriar(int n_grau){

    if (n_grau < 0){

        delete a;

        a = nullptr;

        Poly :: grau = n_grau;

    }else{

        delete [] a;

        a = new double [n_grau + 1];

        Poly :: grau = n_grau;

        for (int i = 0;i<=n_grau;i++){

            (i == grau && i != 0)? a[i] = 1 : a[i] = 0;

        }

    }

}

bool Poly :: empty ()const {

    if(grau<0){

        return 1;

    }else{

        return 0;

    }

}

bool Poly :: isZero ()const{

    if (grau == 0 && a[0] == 0){

        return 1;

    }else{

        return 0;

    }

}

double Poly :: getCoef (int pos){

    double coeficiente;

    try{

        coeficiente = a[pos];

        return coeficiente;

    }catch(double coeficiente){

        return 0;

    }

}

double Poly :: operator[](int n){

    if (n<0 || n>getGrau()){

        return 0;

    }else{

        return getCoef(n);

    }


}

double Poly :: getValor(double x){

    int grau;

    double result = 0;

    if (!empty()){

        grau = getGrau();

        for (int i = grau; i>= 0; i--){

            result += pow(x,i) * a[i];

        }
    }

    return result;
}

double Poly :: operator() (double x){

    return getValor(x);

}

std :: ostream & operator << (std :: ostream & os, Poly & p){

    if (!p.empty()){

        for (int i = p.getGrau(); i >= 0; i--){

            /// Parte exclusiva a polinômios nulos de grau 0.

            if (p[i] == 0){

                if (i == 0 && p.getGrau() == 0){

                    os << p[i];

                }
            }else{

                /// Escreve os sinais dos coeficientes.

                if(p[i]<0){

                    os << "-";

                }else{

                    if ( i != p.getGrau() ) { os << "+"; }

                }
                /// Escreve os coeficientes em módulo

                if (abs(p[i]) != 1.0 || i == 0 ){

                    os << abs(p[i]);

                }

                /// Escrevendo a seguinte parte do polinômio: *X^n .

                if (i != 0){

                    if (abs(p[i]) != 1.0){

                        os << "*";

                    }

                    os << "x";

                    if (i > 1.0){

                        os << "^";
                        os<<i;

                    }
                }
            }
        }
    }

    return os;

}

void Poly :: setCoef (int indice, double valor){

    if (indice >= 0 && indice <= grau){

        a[indice] = valor;

    }else if(indice<0){

        std :: cout<< "ERRO: Índice menor que zero.\n";

    }else{

        std :: cout<< "ERRO: O polinômio tem o grau menor que o índice.\n";

    }

}

std :: istream & operator >> (std :: istream & os , Poly & p){

    double coef;

    if(p.empty()){

        std :: cerr << "Polinômio vazio.\n";

    }else if(p.isZero()){

        std :: cout << "Digite o coeficiente de: x^0. \n";

        std :: cin >> coef;

        p.setCoef(0,coef);

    }else{

        for (int i = p.getGrau(); i >= 0; i--){

            std :: cout << "Digite o coeficiente de: x^" << i << "\n";

            if(i == p.getGrau()){

                std :: cin >> coef;

                while(coef == 0){

                    std :: cout << "Este coeficiente deve ser diferente de zero digite outro valor.\n\n";

                    std :: cin >> coef;

                }

                p.setCoef(i,coef);

            }else{

                std :: cin >> coef;

                p.setCoef(i,coef);

            }
        }
    }
    return os;

}

bool Poly :: salvar (std ::string nome){

    std :: ofstream arquivo;

    arquivo.open(nome);

    if (arquivo.is_open()){

    arquivo << "POLY " << grau << "\n";

    for (int i = 0; i<=grau;i++){

        arquivo<< a[i] << " ";

        if(i == grau){

            arquivo << "\n\n";

        }

    }

    arquivo.close();

    return arquivo.bad();
  }
  else {

    return arquivo.bad();

  }


}

bool Poly :: ler (std ::string nome){

    std :: ifstream arquivo(nome);

    if (!arquivo.is_open()) return false;

    std :: string cabecalho;

    arquivo >> cabecalho;

    if (!arquivo.good()){

        arquivo.close();

        return false;

    }

    int grau_t;

    arquivo >> grau_t;

    if (!arquivo.good() || grau_t<0){

        arquivo.close();

        return false;

    }

    Poly temp(grau_t);

  for (int i=0; i<=grau_t; i++)
  {
      arquivo >> temp.a[i];
      if (!arquivo.good())
      {
        arquivo.close();
        return false; // Encerra os 2 for e a funcao
      }

  }

  *this = temp;

  arquivo.close();
  return true;
}

Poly Poly :: operator = (const Poly & p){

    recriar(p.grau);

    for(int i = 0; i<=grau ; i++){

        a[i]= p.a[i];
    }

    return *this;

}

Poly& Poly :: operator = (Poly &&p){

  if (this != &p){

    delete [] a;

    a = p.a;

    grau = p.grau;

    p.a = nullptr;

    p.grau = 0;

  }

  return *this;

}

Poly Poly :: operator + (Poly&p){


    /// Quem executa a equação está a direita

    int grau_t;

    /// Triagem para distinguir os casos com polinômios nulos e vazios.

    if(p.isZero()){

        return *this;

    }else if(empty()){

        return p;

    }else if(!empty() && p.isZero()){

        return *this;

    }else if(isZero() && !p.empty()){

        return p;

    }else if(grau > p.grau){

            grau_t = grau;

            double vet[grau];

            for (int i = 0 ; i <= grau ; i++ ){

                (i<=p.grau)? vet[i] = a[i]+p[i] : vet[i] = a[i] ;


            }

            //std :: cout<< "Novo polinômio : ";

            /// Avaliação de uma possível redução de grau no polinômio.

            for (int i = grau; i>=0 ; i--){

                ( vet[i] == 0 && grau_t == i )? grau_t-- : grau_t = grau_t;

            }

            /// Gerando o polinômio e preenchendo-o.

            Poly temp(grau_t);

            for (int i = 0 ; i <= grau_t ; i++ ){

                temp.setCoef(i,vet[i]);

            }

            return temp;



        }else if (grau == p.grau){

            grau_t = grau;

            double vet[grau];

            for (int i = 0 ; i <= grau ; i++ ){

                vet[i] = a[i] + p.a[i];

                //std :: cout<<"\t oi"<< vet[i];

            }


            /// Avaliação de uma possível redução de grau no polinômio.

            for (int i = grau; i>=0 ; i--){

                ( vet[i] == 0 && grau_t == i )? grau_t-- : grau_t = grau_t;

            }

            //std :: cout<< "Novo polinômio 2: ";


            /// Gerando o polinômio e preenchendo-o.

            if(grau_t == -1){

                return Poly(0);

            }

            Poly temp(grau_t);
            for (int i = 0 ; i <= grau_t ; i++ ){

                temp.setCoef(i,vet[i]);

            }

            return temp;

        }else{

            grau_t = p.grau;

            double vet[grau_t];

            for (int i = 0 ; i <= p.grau ; i++ ){

                (i<=grau)? vet[i] = a[i]+p[i] : vet[i] = p[i] ;

            }

            //std :: cout<< "Novo polinômio 3: ";

            for (int i = 0 ; i <= p.grau ; i++ ){

                //std :: cout<< vet[i] ;


            }

            /// Avaliação de uma possível redução de grau no polinômio.

            for (int i = p.grau; i>=0 ; i--){

                ( vet[i] == 0 && grau_t == i )? grau_t-- : grau_t = grau_t;

            }

            /// Gerando o polinômio e preenchendo-o.

            if(grau_t == -1){

                return Poly(0);

            }

            Poly temp(grau_t);

            for (int i = 0 ; i <= grau_t ; i++ ){

                temp.setCoef(i,vet[i]);

            }

            return temp;


        }




}

Poly Poly :: operator - (){


    if(empty()){

        return Poly();

    }else if (isZero()){

        return Poly(0);

    }else{

        Poly temp(grau);

        for(int i = 0; i<= grau; i++){

            temp.setCoef(i,-a[i]);

        }

        return temp;

    }

}

Poly Poly :: operator - (Poly&p){

    /// Quem executa a equação está a direita

    int grau_t;

    /// Triagem para distinguir os casos com polinômios nulos e vazios.

    if(p.isZero()){

        return *this;

    }else if(empty()){

        return -p;

    }else if(!empty() && p.isZero()){

        return *this;

    }else if(isZero() && !p.empty()){

        return -p;

    }else if(grau > p.grau){

            grau_t = grau;

            double vet[grau];

            for (int i = 0 ; i <= grau ; i++ ){

                (i<=p.grau)? vet[i] = a[i]-p[i] : vet[i] = a[i] ;


            }

           //std :: cout<< "Novo polinômio : ";

            for (int i = 0 ; i <= grau ; i++ ){

                //std :: cout<< vet[i] ;


            }
            /// Avaliação de uma possível redução de grau no polinômio.

            for (int i = grau; i>=0 ; i--){

                ( vet[i] == 0 && grau_t == i )? grau_t-- : grau_t = grau_t;

            }

            /// Gerando o polinômio e preenchendo-o.

            Poly temp(grau_t);

            for (int i = 0 ; i <= grau_t ; i++ ){

                temp.setCoef(i,vet[i]);

            }

            return temp;



        }else if (grau == p.grau){

            grau_t = grau;

            double vet[grau];

            for (int i = 0 ; i <= grau ; i++ ){

                vet[i] = a[i] - p.a[i];

                //std :: cout<<"\t oi"<< vet[i];

            }


            /// Avaliação de uma possível redução de grau no polinômio.

            for (int i = grau; i>=0 ; i--){

                ( vet[i] == 0 && grau_t == i )? grau_t-- : grau_t = grau_t;

            }

            //std :: cout<< "Novo polinômio 2: ";


            /// Gerando o polinômio e preenchendo-o.

            if(grau_t == -1){

                return Poly(0);

            }

            Poly temp(grau_t);
            for (int i = 0 ; i <= grau_t ; i++ ){

                temp.setCoef(i,vet[i]);

            }

            return temp;

        }else{

            grau_t = p.grau;

            double vet[grau_t];

            for (int i = 0 ; i <= p.grau ; i++ ){

                (i<=grau)? vet[i] = a[i]-p[i] : vet[i] = -p[i] ;

            }

            //std :: cout<< "Novo polinômio 3: ";

            for (int i = 0 ; i <= p.grau ; i++ ){

                //std :: cout<< vet[i] ;


            }

            /// Avaliação de uma possível redução de grau no polinômio.

            for (int i = p.grau; i>=0 ; i--){

                ( vet[i] == 0 && grau_t == i )? grau_t-- : grau_t = grau_t;

            }

            /// Gerando o polinômio e preenchendo-o.

            if(grau_t == -1){

                return Poly(0);

            }

            Poly temp(grau_t);

            for (int i = 0 ; i <= grau_t ; i++ ){

                temp.setCoef(i,vet[i]);

            }

            return temp;


        }



    }

Poly Poly :: operator * (Poly&p){


    if(empty() || p.empty()){

        return Poly();

    }else if(isZero() || p.isZero()){

        return Poly(0);

    }else{


        Poly resposta(grau+p.grau);

        resposta.setCoef(resposta.grau,0);

        for(int i = 0; i<=p.grau ;i++){

            for(int j = 0; j<=grau ;j++){

                resposta.setCoef(i+j,resposta[i+j] + a[j]*p[i]);

            }

        }

        return resposta;

    }
}

Poly Poly :: operator * (double num){

    Poly temp = *this;

    for (int i = 0; i <= grau; i++){

        temp.setCoef(i , a[i] * num);

    }

    return temp;

}

Poly Poly :: operator / ( Poly& denominador){

    /// Tratando os casos de erro.

    if(empty() || denominador.empty()){

        std :: cerr << "Erro: ao menos um dos polinômios não está preenchido.";

        return 0;

    }else if ( denominador.isZero() ){// aqui

        std :: cerr << "Erro: denominador igual a zero.";

        return 0;

    }else if(grau == 0 && denominador.grau == 0 ){ // no calculo do resto aqui retorna o resto.

        Poly ans(0);

        ans.setCoef(0, a[0] / denominador.a[0]);

        return ans ;

    }else if( grau < denominador.grau ){ // no calculo do resto retorna o numerador.

        return Poly (0);

    }else{

        int delta_grau = grau-denominador.grau;

        double coeficiente;

        Poly resp(delta_grau);

        Poly este = *this;

        Poly copia_d = denominador;

        Poly copia_n = *this;

        Poly denominador_de_grau_aumentado;


        int n = 0;

       while(n<=delta_grau){

            coeficiente = copia_n[copia_n.grau]/denominador.a[denominador.grau] ;

            denominador_de_grau_aumentado.recriar(copia_n.grau-denominador.grau);

            denominador_de_grau_aumentado = denominador_de_grau_aumentado * denominador;

            denominador_de_grau_aumentado = denominador_de_grau_aumentado * coeficiente;

            resp.setCoef(delta_grau-n,coeficiente);

            n++;


            copia_n = copia_n - denominador_de_grau_aumentado;

        }

        return resp;

    }

}

Poly Poly :: operator % ( Poly& denominador){

     /// Tratando os casos de erro.

    if(empty() || denominador.empty()){

        std :: cerr << "Erro: ao menos um dos polinômios não está preenchido.";

        return 0;

    }else if ( denominador.isZero() ){

        std :: cerr << "Erro: denominador igual a zero.";

        return 0;

    }else if( grau < denominador.grau ){ // no calculo do resto retorna o numerador.

        return *this;

    }else{

       Poly resolucao  = *this;

       Poly temp  = (*this/denominador);

       temp = temp * denominador;

       resolucao = resolucao - temp ;

       return resolucao;

    }


}

/// Desconstrutor.

Poly :: ~Poly (){

    delete [] a;

    a = nullptr;

    grau = -1;

}
