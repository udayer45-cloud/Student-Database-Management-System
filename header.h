#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<unistd.h>

typedef struct stu
{
        int rollno;
        char name[30];
        float percentage;
        struct stu *next;
} student;

void stud_add(student **);
void stud_del(student **);
void stud_show(student *);
void stud_mod(student *);
void stud_save(student *);
void stud_exit(student **);
void stud_del_all(student **);
void stud_rev_list(student **);
void stud_sort(student *);
