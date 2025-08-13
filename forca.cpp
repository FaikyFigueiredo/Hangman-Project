#include <iostream>
#include <fstream>
#include <cstring>
#include <array>
#include "utilities.cpp"

int getLines(std::string archive){
    int count = 0;
    std::string junk = "";
    std::ifstream text(archive);
    if (text.is_open() == 0){
        std::cout<<"ERRO, VC N TEM PALAVRAS DE HOMEM" << '\n';
        return 0;
    }
    while (std::getline(text, junk)){
        count ++;
    }
    return count;
}

class interface {
    private:

    int defineWordToShow(std::string guesses){
        int i = 0;
        std::string wordBefore;
        wordBefore.append(wordToShow);
        for(i=0;i<word.size();i++){
            int j = 0;
            for(j = 0;j<guesses.size();j++){
                if (word[i] == guesses[j] && wordToShow[i] == '_'){
                    wordToShow[i] = guesses[j];
                }
            }
        }
    return ! compareStrs(wordBefore,wordToShow);
    }

    public:
    std::string word , wordToShow;
    void drawGui(int life){
        switch(life){
            case 6:
                std::cout<<"______\n|     |\n|     |\n|\n|\n|\n|"<< std::endl;
                break;
            case 5:
                std::cout<<"______\n|     |\n|     |\n|     O\n|\n|\n|"<< std::endl;
                break;
            case 4:
                std::cout<<"______\n|     |\n|     |\n|     O\n|     |\n|\n|"<< std::endl;
                break;
            case 3:
                std::cout<<"______\n|     |\n|     |\n|     O\n|    /|\n|\n|"<< std::endl;
                break;
            case 2:
                std::cout<<"______\n|     |\n|     |\n|     O\n|    /|\\\n|\n|"<< std::endl;
                break;
            case 1:
                std::cout<<"______\n|     |\n|     |\n|     O\n|    /|\\\n|    /\n|"<< std::endl;
                break;
        }
    }

    void initializeWordToShow() {
        wordToShow = "";
        int i = 0;
        for(i = 0;i < (word.size());i++ ){
            wordToShow += '_';
        }
    }

    int logicWordToShow(std::string guesses , int *life){
        int takedDamage = defineWordToShow(guesses);
        if ( compareStrs(word,wordToShow) == 0){
            if (takedDamage == 0){
                *life -= 1;
                std::cout<<"Que pena, seu palpite estava incorreto ;-;" << std::endl;
            }else{
                std::cout<<"Que bom, seu palpite estava correto :)"<<std::endl;
            }
        return 0;
        }else{
            std::cout<<"Parabéns, vc descobriu a palavra!!! era " << word<<std::endl;
            return 1;
        }
    }
    void drawWordToShow(){
        int len = wordToShow.size();
        int i = 0;
        for(i=0;i < len;i++){
            std::cout<< wordToShow[i] << " ";
            if (i == len - 1){
                std::cout<<"\n";
             }
        }
    }
};

drawGuesses(std::string guesses){
    int i = 0;
    std::cout<<"Esses são os seus palpites: ";
    for(i = 0; i < guesses.size();i++){
        std::cout<<guesses[i] << " ";
    }
    std::cout<<std::endl;
}

int main(){ 
    std::cout << "Bem vindo ao jogo da forca infinito, dê o seu palpite de letra" << std::endl;
    int wins = 0;
    interface Interface;
    unsigned int lines = getLines("words.txt");
    while(true){
        int line = randomNumber(lines);
        int count = 0;
        std::ifstream text("words.txt");
        if (text.is_open() == 0){
            std::cerr<<"ERRO, VOCE NAO TEM PALAVRAS DE HOMEM" << std::endl;
            return 1;
        }
        while (std::getline(text, Interface.word)){
            count ++;
            if(count == line){
                std::cout<<line<< " " <<count;
                break;
            }
        }
        int life = 6;
        Interface.initializeWordToShow();
        std::string guesses = "";
        while (true){
            if(life <= 0){
                std::cout<<"Infelizmente vc perdeu, a resposta era " << Interface.word << std::endl;
                std::cout<<"Você tinha ganhado " << wins << " vezes" << std::endl;
                std::cin>>Interface.word;
                return 0;
            }
            else{
                char junk = 'a';
                char guess;
                Interface.drawGui(life);
                drawGuesses(guesses);
                Interface.drawWordToShow();
                guess = std::cin.get();
                guesses += guess;
                while(junk != '\n'){
                    junk = std::cin.get();
                }
                if (Interface.logicWordToShow(guesses , &life) == 1){
                    wins += 1;
                    break;
                }
            }
        }
    }
}