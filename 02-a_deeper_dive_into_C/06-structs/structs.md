# C struct Type

There are three steps to defining and using struct types in C programs:

1. Define a struct type that defines the field values and their types.

2. Declare variables of the struct type.

3. Use dot notation to access individual field values in the variable.

-[Structs](structs.c)


## structs are lvalues

An lvalue is an expression that can appear on the left side of an assignment statement. It’s an expression that represents a memory storage location. As we introduce C pointer types and examples of creating more complicated structures that combine C arrays, structs, and pointers, it’s important to think carefully about types and to keep in mind which C expressions are valid lvalues (which can be used on the left side of an assignment statement).

From what we know about C so far, single variables of base types, array elements, and structs are all lvalues. The name of a statically declared array is not an lvalue (you cannot change the base address of a statically declared array in memory). The following example code snippet illustrates valid and invalid C assignment statements based on the lvalue status of different types:

struct studentT {
    char name[32];
    int  age;
    float gpa;
    int  grad_yr;
};

int main(void) {
    struct studentT  student1, student2;
    int x;
    char arr[10], ch;

    x = 10;                 // Valid C: x is an lvalue
    ch = 'm';               // Valid C: ch is an lvalue
    student1.age = 18;      // Valid C: age field is an lvalue
    student2 = student1;    // Valid C: student2 is an lvalue
    arr[3] = ch;            // Valid C: arr[3] is an lvalue

    x + 1 = 8;       // Invalid C: x+1 is not an lvalue
    arr = "hello";   // Invalid C: arr is not an lvalue
                     //  cannot change base addr of statically declared array
                     //  (use strcpy to copy the string value "hello" to arr)

    student1.name = student2.name;  // Invalid C: name field is not an lvalue
                                    // (the base address of a statically
                                    //  declared array cannot be changed)


## Passing into function
Parameter get a copy of struct value when passing structs into function
changing the parameter value can not change to argument value (original value)

But when passing a field of a struct to a function, the semantics match the type of the field 

Thus, changing an element of the array in the function also changes the element’s value in the argument; the semantics of passing the name field match the type of the name field.
-[Passing into funtion](passing_into_function.c)


## Pointer and Structs
Just like C types, can declare variable as a pointer for structs.


    struct studentT s; // on the stack
    struct studentT *sptr;

                     STACK                                 HEAP
          ┌──────────────────────────┐          ┌──────────────────────┐
    main: │       ┌───────────────┐  │          │  ┌────────────────┐  │
          │ sptr: │ addr in heap ─┼──┼──────────┼─►│     "Lars"     │  │
          │       └───────────────┘  │          │  ├────────────────┤  │
          │       ┌───────────────┐  │          │  │       19       │  │
          │    s: │    "Freya"    │  │          │  ├────────────────┤  │
          │       ├───────────────┤  │          │  │      3.5       │  │
          │       │      18       │  │          │  ├────────────────┤  │
          │       ├───────────────┤  │          │  │      2021      │  │
          │       │      4.0      │  │          │  └────────────────┘  │
          │       ├───────────────┤  │          └──────────────────────┘
          │       │     2020      │  │
          │       └───────────────┘  │
          └──────────────────────────┘


And can use the fields like this
               |
    (*sptr).age = 19; //dereferenced
    sptr->age = 19; //short form

    
-[Pointer and structs](pointer_&_structs.c)


## Pointer field in structs

Structs can also be defined to have pointer types as field values.

```
struct personT{
    char *name;
    int age;
};
```


               STACK                                        HEAP
      ┌──────────────────────────┐          ┌───────────────────────────────────────────┐
main: │     ┌──────────────┐     │          │  ┌───┬───┬───┬───┬───┬───┬───┬────┐       │
      │ p1: │ addr in heap ┼─────┼──────────┼─►│ T │ h │ i │ h │ a │ k │ o │ \0 │       │
      │     ├──────────────┤     │          │  └───┴───┴───┴───┴───┴───┴───┴────┘       │
      │     │      22      │     │          │                                           │
      │     └──────────────┘     │          │                                           │
      │     ┌──────────────┐     │          │  ┌──────────────┐                         │
      │ p2: │ addr in heap ┼─────┼──────────┼─►│ addr in heap ┼───┐                     │
      │     └──────────────┘     │          │  ├──────────────┤   │  ┌───┬───┬───┬────┐ │
      │                          │          │  │      19      │   └─►│ Z │ w │ e │ \0 │ │
      └──────────────────────────┘          │  └──────────────┘      └───┴───┴───┴────┘ │
                                            └───────────────────────────────────────────┘


When free the memory, free inside first and free outside later
   free(p1.name);    
   free(p2->name);   // free the string first (inside first)
   free(p2);         // free the structs seconed (outside later)
