#include <iostream>

class Square{
    public:
    Square(){};
    ~Square(){};

    int alive = 0;


    int check_squares(int* arr){
        int result = 0;
        for (int i=0 ; i<9; i++){
            if (i==4){continue;};
            result+=arr[i];
        };  

        return result;
    };



    int alive_rules(int result){
        if (result == 0){
            alive = 0;
        }else if ((result==2)||(result==3)){
            alive = 1;
        }else if (result >= 4){
            alive = 0;
        } return alive;
    };


    int dead_rules(int result){
        if (result == 3){
            alive = 1;
        } else {
            alive = 0;
        } return alive;
    }

    
    int update_square(int* arr){
        int result = check_squares(arr);
        if (arr[4] == 1){alive = alive_rules(result);} 
        else if (arr[4] == 0){alive = dead_rules(result);}
    };



};


int main(){
    Square grid;
    int arr[] = {0,0,1,
                 1,0,1,
                 1,0,1};


    std::cout << grid.check_squares(arr);

    return 0;
}