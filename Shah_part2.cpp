#include <iostream>
#include <sstream>
#include <fstream>
#include <string>
using namespace std;

int main(){
        string line;
        int num = 0;

	ifstream fifo("ex7_Pipe");

	if(!fifo.is_open()){
		return -1;
	}

        while(getline(fifo, line)){
                num++;
                if(line.find("Operation failed") != string::npos){
                        cout<< "Program failed on operation " <<num<<endl;
			fifo.close();
			return 0;
		}
        }
        cout<<"No failures detected" <<endl;
	fifo.close();
        return 0;
}
