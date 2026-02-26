#include<iostream>
#include<string>
#include<ctime>
#include<cstdlib>

bool isValid(std::string n){
    if(n.length()!=3){//whether the number is 3 digits
        return false;
    }

    for(char digit:n){//if any non-numerical letters 
        if(digit<'0'||digit>'9'){
            return false;
        }
    }

    for(size_t i=0;i<3;i++){
        if(n.find(n[i])!=i && n.find(n[i])!=std::string::npos){//if any dupulication
            return false;
        }  
    }

    return true; 
}

void valify(std::string& n){
    while(!isValid(n)){
        std::cout<<"Please enter a digit-unique number (3 digits): ";
        std::cin>>n;
    }
}

void score(std::string a, std::string g){
    int eat=0,bite=0;
    for(int i=0;i<3;i++){
        if(g[i]==a[i]){
            ++eat;
        }else if(g.find(a[i])!=std::string::npos){
            ++bite;
        }
    }
    if(eat!=3){
        std::cout<<"EAT: "<<eat<<" BITE: "<<bite<<"\n";
    }
}

int main(){
    int mode,attempt=0;
    std::string answer,guess;
    std::cout<<"Welcome to my game, numeron!\n";
    std::cout<<"Please select playing mode; 1v1(press 1) or vsComputer(press 2): ";
    std::cin>>mode;

    while(mode!=1 && mode!=2){
        std::cout<<"Please press 1 or 2.\n";
        std::cin>>mode;
    }

    if(mode==1){
        std::cout<<"In 1v1 mode, one of the players will enter a secret number i three digits, and the oher will guess it.\n";
        std::cout<<"If you got a correct number in a correct place, you would get 1 EAT, and in a wrong place, you would get 1 BITE.\n";
        std::cout<<"Player A, please enter a secret number(3 digits): ";
        std::cin>>answer;
        valify(answer);
        
        while(answer!=guess){
            ++attempt;
            std::cout<<"Player B: ";
            std::cin>>guess;
            valify(guess);
            score(answer,guess);
        }
        std::cout<<"Congratulations!! You've got the answer! Attempt: "<<attempt;

    }else if(mode==2){
        std::cout<<"In vsComputer mode, computer will decide a radom number in three digits, and you will guess it.\n";
        std::cout<<"If you got a correct number in a correct place, you would get 1 EAT, and in a wrong place, you would get 1 BITE.\n";
        srand(time(0));
        while(!isValid(answer)){
            int random=rand()%900+100;
            answer=std::to_string(random);
        }
        
        while(answer!=guess){
            ++attempt;
            std::cout<<"Player: ";
            std::cin>>guess;
            valify(guess);
            score(answer,guess);
        }
        std::cout<<"Congratulations!! You've got the answer! Attempt: "<<attempt;
        
    }

    return 0;
}