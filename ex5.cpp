#include <thread>
#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>
using namespace std;

void foo(int id, int target){
	int num;
	srand(time(0) + id);
	while(num != target){
		num = rand() % 10000;
	}

	cout<< "Thread "<< id<< " completed."<<endl;
}

int main(int argc, char* argv[]){
	vector<thread> threads;
	int target = stoi(argv[1]);

	for (int i=0; i<10; i++){
		threads.push_back(thread(foo, i, target));
	}
	for (auto& t : threads){
		t.join();
	}

	cout<<"All threads have finished finding numbers"<<endl;

	return 0;
}
