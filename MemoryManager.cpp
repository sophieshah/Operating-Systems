#include "MemoryManager.h"

Hole::Hole(int start, int length, bool isHole){
    this->start = start;
    this->length = length;
    this->isHole = isHole;
    this->next = nullptr;
}

MemoryManager::MemoryManager(unsigned wordSize, std::function<int(int, void*)> allocator){
	this->wordSize = wordSize;
	this->allocator = allocator;
	memoryBlock = nullptr;
	memoryBlockSize = 0;
}

MemoryManager::~MemoryManager(){
	shutdown();
}

void MemoryManager::initialize(size_t sizeInWords){
    if(memoryBlock != nullptr){
        shutdown();
    }
	if(sizeInWords <= 65536){
        memoryBlockSize = sizeInWords * wordSize;
		this->memoryBlock = (uint8_t*) sbrk(memoryBlockSize);
        this->head = new Hole(0, sizeInWords, true);

    }
    else{
        memoryBlock = nullptr;
    }
}

void MemoryManager::shutdown(){
    if(this->memoryBlock != nullptr){
        sbrk(-(memoryBlockSize));
    }
	this->memoryBlock = nullptr;
	memoryBlockSize = 0;

	Hole* curr = this->head;
    while(curr != nullptr){
        Hole *nextHole = curr->next;
        delete curr;
        curr = nextHole;
    }
    this->head = nullptr;
}

void* MemoryManager::allocate(size_t sizeInBytes){
	if(memoryBlock==nullptr || sizeInBytes==0 || sizeInBytes>memoryBlockSize){
		return nullptr;
	}
	unsigned sizeInWords = ceil((float)sizeInBytes / wordSize);
    uint16_t* list = static_cast<uint16_t*>(getList());

    if(list== nullptr){
        return nullptr;
    }

    int indexOfHole = -1;
    indexOfHole = allocator(sizeInWords, static_cast<void*>(list));
    delete[] list;


	if(indexOfHole == -1){
		return nullptr;
	}

    Hole* curr = this->head;
    while(curr != nullptr){
        if(curr->start == indexOfHole){
            curr->isHole = false;
            if(curr->length > sizeInWords){
                Hole *node = new Hole(curr->start + sizeInWords, curr->length - sizeInWords, true);
                curr->length = sizeInWords;
                node->next = curr->next;
                curr->next = node;
            }
            break;
        }
        curr = curr->next;
    }
    return static_cast<void*>(static_cast<uint8_t*>(this->memoryBlock) + (indexOfHole * this->wordSize));
}

void MemoryManager::free(void *address){
	unsigned byteHole = static_cast<char*>(address) - static_cast<char*>(memoryBlock);
	unsigned wordHole = ceil(byteHole / wordSize);

    Hole* curr = this->head;
    for(curr=this->head; curr != nullptr; curr = curr->next){
        if(curr->start == wordHole){
            curr->isHole = true;
            break;
        }
    }

    curr = this->head;
    while(curr != nullptr && curr->next != nullptr){
        if(curr->isHole && curr->next->isHole){
            Hole* temp = curr->next;
            curr->length += temp->length;
            curr->next = temp->next;
            delete temp;
        }
        curr = curr->next;
    }

}

void MemoryManager::setAllocator(std::function<int(int, void*)> allocator){
	this->allocator = allocator;
}

int MemoryManager::dumpMemoryMap(char *filename){
	ofstream file(filename, ios::out);
	if(file.is_open()){

        uint16_t* list = static_cast<uint16_t*>(getList());
        if(list == nullptr){
            file.close();
            return -1;
        }

        string output = "";

        int listSize = list[0] * 2 + 1;

        for(int i=1; i<listSize; i +=2){
            if(i!=1){
                output += " - ";
            }
            output += '[' + to_string(list[i]) + ", " + to_string(list[i+1]) + ']';
        }
        delete[] list;

        file << output;

        file.close();
		return 0;
	}
	return -1;
}

void* MemoryManager::getList(){
    vector<uint16_t> holes;
    Hole* curr = this->head;
    uint16_t count = 0;

    while(curr != nullptr){
        if(curr->isHole){
            count++;
            holes.push_back(curr->start);
            holes.push_back(curr->length);
        }
        curr = curr->next;
    }

    if(holes.empty()){
        return nullptr;
    }

    uint16_t* returnArr = nullptr;
    if(count > 0){
        returnArr = new uint16_t[(count * 2 + 1)];
    }
    else{
        returnArr = new uint16_t[1];
    }

    if(returnArr == nullptr){
        return nullptr;
    }
    returnArr[0] = count;
    for(int i=0; i<holes.size(); i++){
        returnArr[i+1] = holes[i];
    }


//    for (curr = this->head; curr != nullptr; curr = curr->next) {
//        if (curr->isHole) {
//            cout << "Hole start: " << curr->start << ", length: " << curr->length << endl;
//        }
//    }

    return static_cast<void*>(returnArr);

}

void* MemoryManager::getBitmap(){
    Hole* curr = this->head;
	if(memoryBlock==nullptr){
		return nullptr;
	}

//    int totalBits = 0;
//    while(curr != nullptr){
//        totalBits += curr->length;
//        curr = curr->next;
//    }
//    curr = this->head;

    vector<uint8_t> bitmapVals;
//    int bitmapSize = (totalBits+7) / 8;
//    bitmapVals.resize(bitmapSize, 0);

    for(curr = this->head; curr != nullptr; curr = curr->next){
        for(int i=0; i<curr->length; i++){
            if(curr->isHole){
                bitmapVals.push_back(0);
            }
            else{
                bitmapVals.push_back(1);
            }
        }
    }

    while (bitmapVals.size() % 8 != 0) {
        bitmapVals.push_back(0);
    }

    vector<uint8_t> bitmap;
    uint8_t original = 0;

    for(int i=0; i<bitmapVals.size(); i+=8){
        for(int j=0; j<8; j++){
            original |= (bitmapVals[i+j] << (7-j));
        }
        bitmap.push_back(original);
        original = 0;
    }

    uint8_t reversed = 0;
    for(int i=0; i<bitmap.size(); i++){
        for(int j=0; j<8; j++){
            reversed |= ((bitmap[i] >> j) & 1) << (7-j);
        }
        bitmap[i] = reversed;
        reversed = 0;
    }
    uint8_t lowByte = bitmap.size() & 0xFF;
    uint8_t highByte = (bitmap.size() >> 8) & 0xFF;

    bitmap.insert(bitmap.begin(), highByte);
    bitmap.insert(bitmap.begin(), lowByte);

    //vector<uint8_t>* newBitmap = new vector<uint8_t>(bitmap.size());
    uint8_t* newBitmap = new uint8_t[bitmap.size()];
    if(newBitmap == nullptr){
        return nullptr;
    }
//    for(int i=0; i<bitmap.size(); i++){
//        newBitmap->push_back(bitmap[i]);
//    }
    copy(bitmap.begin(), bitmap.end(), newBitmap);

    return static_cast<void*>(newBitmap);
}

unsigned MemoryManager::getWordSize(){
	return wordSize;
}

void* MemoryManager::getMemoryStart(){
	return memoryBlock;
}

unsigned MemoryManager::getMemoryLimit(){
	return memoryBlockSize;
}


int bestFit(int sizeInWords, void *list){
    uint16_t* newList = static_cast<uint16_t*>(list);
	int index = -1;
	int size = INT_MAX;

    if(newList == nullptr || newList[0] == 0){
        return -1;
    }

	for(int i=1; i<newList[0]*2+1; i+=2){
		if(newList[i+1] >= sizeInWords && newList[i+1] < size && newList[i+1] > 0){
			size = newList[i+1];
			index = newList[i];
		}
	}
	return index;
}

int worstFit(int sizeInWords, void *list){
    uint16_t* newList = static_cast<uint16_t*>(list);
    int index = -1;
    int size = -1;

    if(newList == nullptr || newList[0] == 0){
        return -1;
    }

    for(int i=1; i<newList[0]*2+1; i+=2){
        if(newList[i+1] >= sizeInWords && newList[i+1] > size){
            size = newList[i+1];
            index = newList[i];
        }
    }
    return index;
}
