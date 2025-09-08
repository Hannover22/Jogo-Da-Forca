#include <stdio.h>
#include <iostream>
#include <stdlib.h>
#include <string>
#include <locale.h>
#include <time.h>

using namespace std;

void limpaTela(){
    system("CLS");
}

string retornaPalavraAleatoria(){
    srand((unsigned)time(NULL));
    cout << "Jogo iniciado\n";
    string palavras[3] = {"abacaxi", "manga", "morango"};
    int indiceAleatorio = rand()%3;

    return palavras[indiceAleatorio];
}


string retornaPalavraComMascara(string palavra, int tamanho){
    int cont = 0;

    string palavraComMascara;

    while(cont < tamanho){
        palavraComMascara += "_";
        cont++;
    }
    return palavraComMascara;
}

void exibeStatus(string palavraComMascara, string letrasArriscadas, string mensagem, int tamanho, int tentativasRestantes){
    cout << mensagem;
    cout << "\nPalavra: " << palavraComMascara << "(Tamanho da palavra: " << tamanho << ")";
    cout << "\nTentativas restantes: " << tentativasRestantes;

    int cont;
    cout << "\nLetras já arrisadas:";
    for(cont = 0 ;cont < letrasArriscadas.size(); cont++){
        cout << letrasArriscadas[cont] << ", ";
    }
}

void acertaPalavra(){

}


int jogarsozinho(){

    string palavra = retornaPalavraAleatoria();

    int tamanho = palavra.size();

    string palavraComMascara = retornaPalavraComMascara(palavra, tamanho);

    bool jaDigitou = false, acertouLetra = false;
    string letrasArriscadas, mensagem, palavraChute;
    int cont, opcao;
    char letra;
    int maximo = 10, tentativas = 0;
    while(palavra != palavraComMascara && maximo - tentativas > 0){

        limpaTela();

        exibeStatus(palavraComMascara, letrasArriscadas, mensagem, tamanho, maximo-tentativas);
        cout << "\nDigite uma letra (Ou digite 1 para arriscar uma palavra): ";
        cin >> letra;

        if(letra == '1'){
            cout << "\nPalavra a ser arriscada: ";
            cin >> palavraChute;
            if(palavraChute == palavra){
                palavraComMascara = retornaPalavraAleatoria();
                cout << "\nVocê acertou a palavra";
            }
            else{
                tentativas = maximo;
            }
        }

        for(cont=0;cont<tentativas;cont++){
            if(letrasArriscadas[cont] == letra){
                mensagem = "Essa letra já foi digitada!\n";
                jaDigitou = true;
            }
        }

        if(jaDigitou == false){
            letrasArriscadas += letra;

            for(cont=0;cont<tamanho;cont++){
                if(palavra[cont] == letra){
                palavraComMascara[cont] = palavra[cont];
                acertouLetra = true;
                }
            }
            if(acertouLetra == false){
                mensagem = "Você errou uma letra\n";
            }
            else{
                mensagem = "Você acertou uma letra!\n";
                acertouLetra = false;
            }
            jaDigitou = false;
            tentativas++;
        }
        jaDigitou = false;
        acertouLetra = false;
    }

    if(palavra == palavraComMascara){
        cout << "\nParabens, voce venceu!\n\n";
        cout << "Deseja reiniciar?(1 = Sim // 2 = Não): ";
        cin >> opcao;
        return opcao;
    }
    else{
        cout << "Game Over";
        cout << "Deseja reiniciar?(1 = Sim // 2 = Não): ";
        cin >> opcao;
        return opcao;
    }
}

void menuinicial(){

    setlocale(LC_ALL, "");

    int opcao = 0;

    while(opcao < 1 || opcao > 3){
        limpaTela();

        cout << "Bem vindo ao jogo";
        cout << "\n1 - Jogar";
        cout << "\n2 - Sobre";
        cout << "\n3 - Sair";
        cout << "\nEscolha uma opção e aperte ENTER: ";
        cin >> opcao;

        switch(opcao){
            case 1:
                if(jogarsozinho() == 1){
                    menuinicial();
                }
                break;
            case 2:
                cout << "Informações do jogo";
                break;
            case 3:
                cout << "Até mais";
                break;
        }
    }
}

int main(){
    srand((unsigned)time(NULL));
    menuinicial();
    return 0;
}
