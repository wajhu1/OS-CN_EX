#include <iostream>

int add(int &a, int &b){
    return a + b;
}

int mx(int &a, int &b , int &c){
    int d = 0;
    d = add(a,b);
    d = add(d ,c);
    return d;

}

int main(int argc, char * argv[]){
    int itest = 100;
    int itest2 = 101;
    int itest3 = 102;
    const char *str = "hello world";
    std::cout << "parameter is:"<<itest <<"str is:"<<str<<std::endl;
    for(int i = 0; i < argc; ++i){
        std::cout << argv[i]<<" ";
    }
    int sum = mx(itest,itest2 ,itest3 );
    std::cout <<"world sum:" << sum <<std::endl;
    return 0;
}