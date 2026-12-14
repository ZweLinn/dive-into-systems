#include <stdio.h>
#include <string.h>

// define a new struct type
struct studentT {
  char name[64];
  int age;
  float gpa;
  int grad_year;
};

int main(void) {

  struct studentT student1, student2; // declare struct variable

  // access field

  student1.age = 22;
  strcpy(student1.name, "Jhon");
  student1.gpa = 3.5;
  student1.grad_year = 2024;

  // structs are lvalues
  student2 = student1;

  printf("student2 \n Name:%s \n  Age:%i \n GPA:%f \n  Graduation_year:%i \n",
         student2.name, student2.age, student2.gpa, student2.grad_year);

  strcpy(student2.name, "James");
  student2.age = student1.age + 4;


  return 0;
}
