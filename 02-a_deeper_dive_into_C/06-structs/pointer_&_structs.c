
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
struct studentT {
    char  name[64];
    int   age;
    float gpa;
    int   grad_yr;
};
int main(void){

    struct studentT s;  //on the stack
    struct studentT *sptr; // on the heap( currently there is no structs)

    strcpy(s.name, "Freya");
    s.age = 18;
    s.gpa = 4.0;
    s.grad_yr = 2020;

    sptr = malloc(sizeof(struct studentT)); // take place on heap

    if(sptr ==NULL){
        printf("ERROR: malloc failed!\n");
        exit(1);
    }


    (*sptr).age = 19; //dereferenced
    sptr->age = 19; //short form

    printf("sptr's age : %i \n", sptr->age);
    return 0;
}
