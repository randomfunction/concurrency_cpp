#include<iostream>
#include<thread>
using namespace std;

int counter=0;

void process(){
    for(int i=0;i<1000000;i++){
        counter++;
    }
}

int32_t main(){
    thread t1(process);
    thread t2(process);

    t1.join();
    t2.join();
    cout<<"Expected counter value: 2000000\n";
    cout<<"Real Counter: "<<counter<<endl;
}
