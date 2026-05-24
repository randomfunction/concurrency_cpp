#include<bits/stdc++.h>
#include<thread>
#include<chrono>
using namespace std;

void poll_market_data(int feed_id){
    cout<<"Thread"<<feed_id<<": Connecting to feed"<<endl;
    this_thread::sleep_for(chrono::milliseconds(100));
    cout<<"Thread"<<feed_id<<": processing completed"<<endl;
}

int32_t main(){
    cout<<"Starting data feed handler"<<endl;
    thread feed_thread(poll_market_data,1);
    cout<<"Other work"<<endl;
    feed_thread.join();
    cout<<"Main shutting down"<<endl;
    return 0;
}