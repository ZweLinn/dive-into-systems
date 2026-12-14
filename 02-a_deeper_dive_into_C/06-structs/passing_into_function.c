#include <stdio.h>
#include <string.h>

struct studentT {
  char name[64];
  int age;
  float gpa;
  int grad_year;
};

int checkID(struct studentT s, int min_age);
void changeName(char *old, char *new);

int main(void) {
    int can_vote;

  struct studentT student1, student2;

  student1.age = 22;
  strcpy(student1.name, "Jhon");
  student1.gpa = 3.5;
  student1.grad_year = 2024;

  student2 = student1;
  strcpy(student2.name, "James");
  student2.age = student1.age + 4;


  //passing
  can_vote = checkID(student1, 18);

  printf("Can student 1 vote : %i\n" , can_vote );
  can_vote=checkID(student2, 18);
  printf("Can student 2 vote : %i\n" , can_vote );

  // passing a struct field value
  changeName(student2.name, "Owen");
  printf("student 2's name is now %s\n", student2.name);

  return 0;
}

int checkID(struct studentT s, int min_age) {
  int ret = 1;

  if (s.age < min_age) {
    ret = 0;
    // changes age field IN PARAMETER COPY ONLY
    s.age = min_age + 1;

  }
  return ret;
}

void changeName(char *old, char *new) {
    if ((old == NULL) || (new == NULL)) {
        return;
    }
    strcpy(old,new);
}
