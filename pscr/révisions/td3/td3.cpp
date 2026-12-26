#include <iostream>
#include <thread>
#include <vector>
#include <chrono>

using namespace std;
void work (int index) {
    cout << "started "<< index << endl;
    auto r = mtrand(0,1000); // 0 to 999 msec
    this_thread::sleep_for (chrono::milliseconds(r));
    cout << "finished "<< index << endl;
}

//1
void createAndWait(int N){
    vector<thread> v;
    v.reserve(N);
    for(int i = 0; i<N; ++i){
        v.emplace_back(work, i);
    }
    for(auto& t : v){
        t.join();
    }
}

const int NB_THREAD = 10;
//2
for(int i = 0; i<NB_THREAD; ++i){
    threads.emplace_back(jackpot, ref(c));
}