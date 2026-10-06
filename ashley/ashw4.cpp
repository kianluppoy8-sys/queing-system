#include <iostream>
#include <string>
using namespace std;

int main() {
   string queue[3] = {"D001", "D002", "D003"};
   
   cout << "Serving Student: " << queue[0] << "\n";
   
   queue[0] = queue[1];
   queue[1] = queue[2];
   queue[2] = "";
   
   cout << "Next student moved to front: " << queue[0];
   
    return 0;
}
