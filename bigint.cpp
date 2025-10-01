#include "bigint.h"
#include <cmath>
#include <climits>
#include <string>

using namespace std;

/// Classe BigInt
// Construtor padrão
BigInt::BigInt(){
    zero();
}

// Construtor por cópia
BigInt::BigInt(const BigInt& B){
    neg = B.neg;
    nDig = B.nDig;
    if (nDig > 0){
        d = new int8_t[nDig];
        for(int i = 0; i < nDig; i++) d[i] = B.d[i];
    }
    else d = nullptr;
}

// Construtor por movimento
BigInt::BigInt(BigInt&& B) noexcept{
    neg = B.neg;
    nDig = B.nDig;
    d = B.d;

    B.neg = 0;
    B.nDig = 0;
    B.d = nullptr;
}

// Construtor Específico publico (conversor de long long int)
BigInt::BigInt(long long int number){
    neg = number < 0;

    if(number == 0) nDig = 1;
    else nDig = 1+(int)(log10(fabs(number)));

    d = new int8_t[nDig];
    for(int i = 0; i < nDig; i++){
        d[i] = abs(number%10);
        number = abs(number/10);
    }
}

// Construtor Específico publico (não é conversor de tipo)
BigInt::BigInt(const std::string S){
    zero();
    // verifica se é vazia
    if(S.empty()) {
        cerr << "\nerr: String vazia!\n";
        return;
    }
    int ini = 0;
    bool isNeg = false;
    // verifica se primeiro caractere é + ou -
    if(S[0] == '+' || S[0] == '-'){
        // verifica se o unico digito é + ou -
        if(S.size() == 1){
            cerr << "\nerr: String soh tem sinal!\n";
            return;
        }
        isNeg = S[0] == '-';
        ini = 1;
    }

    neg = isNeg;
    nDig = S.size()-ini;
    delete[] d;
    d = new int8_t[nDig];

    // verifica se algum caractere é invalido
    for(int i = 0; i < nDig; i++){
        char c = S[S.size()-1-i];
        if(!std::isdigit(c)){
            zero();
            cerr << "\nerr: Digito nao esperado na String!\n";
            return;
        }
        d[i] = (uint8_t)(c-'0');
    }
    correct();
}

// Construtor Específico privado
BigInt::BigInt(const bool isNeg, const int Size){
    neg = isNeg;
    nDig = Size >= 0 ? Size : 0;
    if(nDig > 0){
        d = new int8_t[nDig];
        for(int i = 0; i < nDig; i++) d[i] = 0;
    }
    else d = nullptr;
}

// Destrutor
BigInt::~BigInt(){
    delete[] d;
}



/// Metodos da classe
// Publicos
void BigInt::zero(){
    neg = false;
    nDig = 1;
    d = new int8_t[nDig];
    d[0] = 0;
}

bool BigInt::isNeg() const{
    return neg;
}

int BigInt::size() const{
    return nDig;
}

bool BigInt::isZero() const{
    return (nDig == 1 && d[0] == 0);
}

long long int BigInt::toInt() const{
    long long int val = 0;

    for(int i = nDig-1; i >= 0; i--){
        val = 10*val + d[i];
        // verifica overflow
        // em modulo LLONG MIN eh maior q LLONG MAX em 1
        if(val<0) {
            cerr << "\nerr:Valor fora dos limites!\n";
            return 0;
        }
    }
    if(neg) val = -val;
    return val;
}

void BigInt::division(const BigInt& D, BigInt& Q, BigInt& R) const{
    Q.zero();
    if(isZero() || D.isZero()){
        if(D.isZero()) cerr << "\nerr: Dividendo eh zero!\n";
        R.zero();
        return;
    }
    if(abs(*this) < abs(D)){
        R = *this;
        return;
    }
    R.zero();
    for(int i = nDig-1; i >= 0; i--){
        if(!(R.isZero())) R = R << 1;
        R.d[0] = d[i];

        int div = 0;
        while (R >= abs(D)){
            R = R - abs(D);
            div++;
        }
        if(!Q.isZero()) Q = Q << 1;
        Q.d[0] = div;
    }
    Q.neg = neg != D.isNeg();
    if(!R.isZero()) R.neg = neg;
    return;
}

// Privados
void BigInt::correct(){
    // Configura bigint como zero em caso de parametros invalidos
    if(nDig <= 0 || d == nullptr){
        delete[] d;
        zero();
        return;
    }

    BigInt tmp = *this;
    // Remove zeros à esquerda
    while(tmp.nDig > 1 && d[tmp.nDig-1] == 0) tmp.nDig--;

    // Caso tenha zeros removidos realoca o espaço adequado
    if(tmp.nDig != nDig){
        neg = tmp.neg;
        nDig = tmp.nDig;
        delete[] d;
        d = new int8_t[nDig];
        for(int i = 0; i < nDig; i++) d[i] = tmp[i];
    }
    // Valida o sinal do bigint
    if(nDig == 1){
        if(d[0] < 0){
            neg = true;
            d[0] = -d[0];
        }
        if(d[0] == 0) neg = false;
    }
}

void BigInt::increment(){
    int8_t k = 0;
    d[k]++;
    // incrementa em cascata do menos significativo para mais significativo
    // verificando estouro de 10 unidades por posição
    while(k < nDig-1 && d[k] > 9){
        d[k] = 0;
        k++;
        d[k]++;
    }
    // se digito mais significativo for maior que 9, incrementa nDig
    if((k == nDig-1) && d[k] > 9){
        BigInt tmp = *this;
        nDig++;
        delete[] d;
        d = new int8_t[nDig];
        for(int i = 0; i < nDig-1; i++){
            d[i] = tmp[i];
        }
        d[nDig-2] = 0;
        d[nDig-1] = 1;
    }
}

void BigInt::decrement(){
    int8_t k = 0;
    d[k]--;
    // decrementa em cascata do menos significativo para mais significativo
    // verificando estouro de 0
    while(k < nDig-1 && d[k] < 0){
        d[k] = 9;
        k++;
        d[k]--;
    }
    // se digito mais significativo for menor que 0, decrementa nDig
    if((k == nDig-1) && d[k] <= 0){
        // chama função de correção que remove zeros e ajusta o bigint
        correct();
    }
}



/// Sobrecarga de operadores
/// Operadores aritiméticos
BigInt& BigInt::operator++(){
    if(neg) decrement();
    else    increment();
    return *this;
}

BigInt& BigInt::operator--(){
    if(neg) increment();
    else    decrement();
    return *this;
}

BigInt BigInt::operator++(int){
    BigInt tmp = *this;
    ++(*this);
    return tmp;
}

BigInt BigInt::operator--(int){
    BigInt tmp = *this;
    --(*this);
    return tmp;
}

const BigInt& BigInt::operator+() const{
    return *this;
}

BigInt BigInt::operator-() const{
    BigInt tmp = *this;
    if (!isZero()) tmp.neg = !tmp.neg;
    return tmp;
}

BigInt BigInt::operator+(const BigInt& B) const{
    if(neg == B.isNeg()){
        BigInt C(neg, 1+max(nDig, B.size()));
        int carry = 0;
        for(int i = 0; i < C.size(); i++){
            C.d[i] = (*this)[i] + B[i] + carry;
            if(C.d[i] > 9) {
                C.d[i] -= 10;
                carry = 1;
            }
            else carry = 0;
        }
        C.correct();
        return C;
    }
    else{
        if(abs(*this) >= abs(B)){
            BigInt C(neg, nDig);
            int borrow = 0;
            for(int i = 0; i < C.size(); i++){
                C.d[i] = (*this)[i] - B[i] - borrow;
                if(C.d[i] < 0) {
                    C.d[i] += 10;
                    borrow = 1;
                }
                else borrow = 0;
            }
            C.correct();
            return C;
        }
        else {
            return B+(*this);
        }
    }
}

BigInt BigInt::operator-(const BigInt& B) const{
    return (*this)+(-B);
}

BigInt BigInt::operator*(const BigInt& B) const{
    if(isZero() || B.isZero()) return 0;
    BigInt C(neg != B.isNeg(), nDig+B.size());
    for(int i = 0; i < nDig; i++){
        if (d[i] != 0){
            for(int j = 0; j < B.size(); j++){
                if(B[j] != 0){
                    int k = i+j;
                    C.d[k] += d[i]*B[j];
                    while(C.d[k] > 9){
                        int carry = C[k]/10;
                        C.d[k] = C[k]%10;
                        k++;
                        C.d[k] += carry;
                    }
                }
            }
        }
    }
    C.correct();
    return C;
}

BigInt BigInt::operator!() const{
    BigInt C;
    if(neg){
        cerr << "\nerr: Fatorial de numero negativo!\n";
        return C;
    }
    C = 1;
    for(int N = 2; N <= toInt(); N++) C = C*N;

    return C;
}

BigInt BigInt::operator<<(int N) const{
    if (N <= 0 || isZero()) return (*this);
    BigInt C(neg, nDig+N);
    for(int i = 0; i < C.size(); i++){
        if (i < N) C.d[i] = 0;
        else C.d[i] = d[i-N];
    }
    return C;
}

BigInt BigInt::operator>>(int N) const{
    if (N <= 0 || isZero()) return (*this);
    if (N >= nDig) return 0;
    BigInt C(neg, nDig-N);
    for(int i = 0; i < C.size(); i++) C.d[i] = d[i+N];
    return C;
}

BigInt BigInt::operator/(const BigInt& D) const{
    BigInt Q, R;
    (*this).division(D, Q, R);
    return (Q);
}

BigInt BigInt::operator%(const BigInt& D) const{
    BigInt Q, R;
    (*this).division(D, Q, R);
    return (R);
}


/// Operadores lógicos
bool BigInt::operator==(const BigInt& B) const{
    if (neg != B.isNeg()) return false;
    if (nDig != B.size()) return false;
    for(int i = 0; i < nDig; i++){
        if (d[i] != B[i]) return false;
    }
    return true;
}

bool BigInt::operator!=(const BigInt& B) const{
    return !(*this==B);
}

bool BigInt::operator<(const BigInt& B) const{
    if (neg != B.isNeg()) return neg;
    bool positive = !neg && !B.isNeg();
    bool A_lt_B = false;
    if (nDig > B.size()) A_lt_B = false;
    else if (nDig < B.size()) A_lt_B = true;
    else{
        for(int i = nDig-1; i >= 0; i--){
            if (d[i] != B[i]){
                A_lt_B = d[i] < B[i];
                i = 0;
            }
        }
    }
    return (positive == A_lt_B);
}

bool BigInt::operator>(const BigInt& B) const{
    return B<(*this);
}

bool BigInt::operator<=(const BigInt& B) const{
    return !(B<*this);
}

bool BigInt::operator>=(const BigInt& B) const{
    return !(*this<B);
}

/// Operadores de consulta e atribuição
int BigInt::operator[](const int index) const{
    if(index >= nDig || index < 0) return 0;
    return (int)d[index];
}

// Operador= (copia)
BigInt& BigInt::operator=(const BigInt& B){
    if(this != &B){
        delete d;

        neg = B.isNeg();
        nDig = B.size();
        if(nDig > 0) {
            d = new int8_t[nDig];
            for (int i = 0; i < nDig; i++) d[i] = B[i];
        }
        else d = nullptr;
    }
    return *this;
}

// Operador= (movimento)
BigInt& BigInt::operator=(BigInt&& B) noexcept{
    delete[] d;
    neg = B.isNeg();
    nDig = B.size();
    d = B.d;

    B.neg = 0;
    B.nDig = 0;
    B.d = nullptr;

    return *this;
}


/// Função abs
BigInt abs(const BigInt& B){
    BigInt tmp = B;
    tmp.neg = false;
    return tmp;
}



/// Streams
// Leitura >>
std::istream& operator>>(std::istream& I, BigInt& B){
  int c;
  // Valor inicial vazio (invalido, precisa ser modificado durante a funcao)
  B = BigInt(false, 0);
  // Testa a stream de entrada e descarta separadores (ENTER, ESPACO, TAB) iniciais.
  istream::sentry s(I);
  // Soh faz alguma coisa se nao houve erro no teste e na leitura iniciais da stream.
  // Em caso de erro, o BigInt vazio serah modificado pelo correct que vem apos o
  // bloco if (s) {...}, que o farah ser zero (size==1, d[0]==0).
  if (s){
    // Inspeciona o primeiro caractere que serah lido
    c = I.peek();
    // Testa se o primeiro caractere eh um sinal.
    // Se for, consome (elimina do buffer), processa e inspeciona o proximo caractere.
    if (c == '+' || c == '-'){
      // Consome
      c = I.get();
      // Atribui o sinal
      B.neg = c == '-';
      // Obtem o proximo caractere
      c = I.peek();
    }
    // Testa se eh um caractere valido: digitos 0 a 9
    while (isdigit(c)){
      // Consome do buffer
      c = I.get();
      // Faz o BigInt manter o sinal e passar a ter size()+1 digitos,
      // avancando todos para uma posicao mais significativa aa frente:
      //   depois[i+i] <- antes[i]
      BigInt tmp = B;
      B.nDig++;
      delete[] B.d;
      B.d = new int8_t[B.size()];
      for(int i = 0; i < B.size()-1; i++){
        B.d[i+1] = tmp.d[i];
      }
      // Acrescenta o novo digito como sendo o primeiro (o menos significativo)
      //   depois[0] <- converte_int8_t(c-'0')
      B.d[0] = static_cast<int8_t>(c-'0');
      // Inspeciona o proximo caractere que vai ser lido
      c = I.peek();
    }
    if (B.size() == 0) I.setstate(ios::failbit);
    // Em caso de erro, o BigInt vazio serah modificado pelo correct logo a seguir,
    // que o farah ser zero (size==1, d[0]==0).
  }
  // Corrige eventuais erros na digitacao
  B.correct();
  // Encerra a digitacao
  return I;
}

// Escrita <<
std::ostream& operator<<(std::ostream& O, const BigInt& B){
    // imprime o sinal - caso necessário
    if (B.isNeg()) O << '-';
    // imprime os dígitos
    for (int i = B.size()-1; i >= 0; --i) O << B[i];

    return O;
}
