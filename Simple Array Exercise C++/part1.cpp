
//COMP371 - Computer Graphics


#include <iostream>

int* createArray(int size) {
    return new int[size];
}

void initializeArray(int* array, int size) {
    for (int i = 0; i < size; i++) {
        array[i] = i;
    }

}

void printArray(int* array, int size) {
    for (int i=0; i < size; i++) {
        std::cout << array[i] << ", ";
    }
    std::cout << std::endl;
}

void deleteArray(int* array) {
    delete[] array;
}


int main() {

    int size = 0;
    std::cout << "\nEnter the size of your array: ";
    std:: cin >> size;

    int *array = createArray(size);
    initializeArray(array, size);
    std::cout << "\nYour array has the following members: ";
    printArray(array, size);
    std::cout << "\nDeleting Array..." << std::endl;
    deleteArray(array);
    std::cout << "Array Successfully Deleted\n";


return 0;
}
