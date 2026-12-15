#include <iostream>
#include <vector>
#include <ctime>
#include <iomanip>
using namespace std;
//This class includes all the functions to run a game of Deal or No Deal
class playGame{
private:
    vector<float> briefCases;
    vector<bool> openedCases;
public:
    //When a case is chosen by the user, it is marked as opened(true) in the openedCases vector
    void caseChosen(int briefcase){
        cout<<"----------------------------------------------------------"<<endl;
        cout<<"Case "<<briefcase+1<<" contains...\n $"<<briefCases[briefcase]<<"!\n";
        cout<<"----------------------------------------------------------"<<endl;
        openedCases[briefcase]=true;//marks the case as opened
    }
    //Prints each of the non-opened cases in a vector
    void print(){
        cout<<"Remaining cases: \n";
        for(int i=0;i<openedCases.size();i++){
            if(openedCases[i]==false){
                cout<<"Case "<<i+1<<endl;
            }
        }
    }
    //Runs a round of Deal or No Deal, for each pick in  a round, selects a briefcase and calls the caseChosen function
    void playRound(int roundNumber,int playerCase){
        int selection;
        int picks;
        //For the first few rounds, the player chooses multiple cases to remove
        if(roundNumber<6){
            picks=6-roundNumber;
        }else{picks=1;}
        //For each pick, the player chooses a briefcase to open, revealing the money inside
        for(int i=0;i<picks;i++){
            print();
            while(true){
                cout<<"Choose a briefcase to open: ";
                cin>>selection;
                if(selection>=1 && selection<=briefCases.size() && !openedCases[selection-1] && openedCases[selection-1]!=playerCase){
                    break;
                }
            }
            //Calls the caseChosen function for the case the player selected
            caseChosen(selection-1);
        }
    }
    //Calculates the offer the "banker" will give to the player at the end of each round
    float bankerOffer(int roundNumber){
        float sum=0,avg;
        int count=0;
        for(int i=0;i<briefCases.size();i++){
            if(!openedCases[i]){
                sum+=briefCases[i];
                count++;
            }
        }
        if(count==0){return 0;}
        avg=sum/count;
        if(roundNumber<4){
            return avg*.2;
        }else if(roundNumber<7){
            return avg*.6;
        }else{
            return avg*.8;
        }
    }
    //Randomizes the money in the cases
    void shuffleCases(){
        for(int i=briefCases.size()-1;i>0;i--){
            int j=rand() % (i+1);
            float placeholder=briefCases[i];
            briefCases[i]=briefCases[j];
            briefCases[j]=placeholder;
        }
    }
    //Combines all the other functions together to run the complete game
    void run(){
        while(true){
            //The values of each briefcase stored in a vector
            briefCases={.01,1,5,10,50,100,500,1000
                          ,5000,10000,25000,50000,75000,100000,200000,300000,400000,500000,750000,1000000};
            openedCases=vector<bool>(20,false);//creates a list to track opened cases
            shuffleCases();
            int luckyBox;
            char decision;
            bool deal=false;
            char again;
            cout<<"WELCOME TO DEAL OR NO DEAL!"<<endl;
            cout<<"----------------------------------------------------------"<<endl;
            cout<<"Choose your Lucky Box (1-20): ";//Player chooses their box
            do{
                cin>>luckyBox;
            }while(luckyBox<1 || luckyBox>20);
            float playerCase=briefCases[luckyBox-1];
            openedCases[luckyBox-1]=true;
            for(int round=1;round<=9;round++){
                cout<<"----------------------------------------------------------"<<endl;
                cout<<"Round "<<round<<endl;
                cout<<"----------------------------------------------------------"<<endl;
                playRound(round,luckyBox-1);
                int casesLeft=0;
                for(bool briefcase:openedCases){
                    if(!briefcase){casesLeft++;}
                }if(casesLeft<=1){break;}
                float offer=bankerOffer(round);
                cout<<"Banker Offer: $"<<offer<<endl;
                cout<<"----------------------------------------------------------"<<endl;
                cout<<"Deal or No Deal?(d/n): ";
                cin>>decision;
                cout<<"----------------------------------------------------------"<<endl;
                //When accepting the deal, the game ends
                if(decision=='d' || decision=='D'){
                    cout<<"You accepted the deal: $"<<offer<<endl;
                    cout<<"Your case had $"<<playerCase<<endl;
                    deal=true;
                    break;
                }
            }
            if(!deal){
                cout<<"----------------------------------------------------------"<<endl;
                cout<<"Your case contains.... \n\n$"<<playerCase<<"!"<<endl;
                cout<<"----------------------------------------------------------"<<endl;
            }
            //Replayability
            cout<<"Play again? (y/n): ";
            cin>>again;
            cout<<"----------------------------------------------------------"<<endl;
            if(again!='y' && again!='Y'){
                break;
            }
        }
        cout<<"Thanks for playing Deal or No Deal!\n";
    }
};

int main(){
    srand(time(0));
    cout<<fixed<<setprecision(2);
    playGame game;
    game.run();
    return 0;}
