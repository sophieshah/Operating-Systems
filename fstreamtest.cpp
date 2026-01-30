#include <iostream>
#include <fstream>
using namespace std;

int main(){
    fstream file;
    file.open("sample1.wad", ios::in | ios::out | ios::binary);
    char magic[5];
    magic[4] = '\0';
    uint32_t numberOfDescriptors;
    uint32_t descriptorOffset;

    file.read(magic, 4);
    file.read((char*)&numberOfDescriptors, 4);
    file.read((char*)&descriptorOffset, 4);

    cout << "Magic:" << magic << endl;
    cout << "Num desc:" << numberOfDescriptors << endl;
    cout << "Desc offset:" << descriptorOffset << endl;
    return 0;
}