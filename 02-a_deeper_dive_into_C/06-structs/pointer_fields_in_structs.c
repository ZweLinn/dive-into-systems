
#include <stdlib.h>
#include <string.h>

struct personT{
    char *name;
    int age;
};
int main(void){

    struct personT p1, *p2;

    //p1 : struct is on stack , name string is on heap
    p1.name = malloc(sizeof(char) * 8);
    strcpy(p1.name, "Thihako"); // "Thihako" 7  + '\0'

   //p2 : both struct and string are on heap

   p2  = malloc(sizeof(struct personT)); //struct first
   p2->name = malloc(sizeof(char) * 4) ; //and name

   strcpy(p2->name,"Zwe"); // "Zwe " 3 + '\0'

   free(p1.name);
   free(p2->name);   // free the string first (inside first)
   free(p2);         // free the structs seconed (outside later)
    return 0;
}
