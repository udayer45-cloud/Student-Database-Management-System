#include "header.h"

int c = 0;

int main()
{
        char op;
        student *headptr = NULL;
        system("clear");

        while(1)
        {
                printf("\n");
                printf("\033[32m*****STUDENT RECORD MENU*****\n\033[0m");
                printf("a/A :add new record\n");
                printf("d/D :delete a record\n");
                printf("s/S :show the list\n");
                printf("m/M :modify a record\n");
                printf("v/V :save\n");
                printf("e/E :exit\n");
                printf("t/T :sort the list\n");
                printf("l/L :delete all the records\n");
                printf("r/R :reverse the list\n");
                printf("\nEnter your choice:\n");
                scanf(" %c", &op);
                op |= 1 << 5;

                switch(op)
                {
                        case 'a': stud_add(&headptr);  break;
                        case 's': stud_show(headptr);  break;
                        case 'd': stud_del(&headptr);  break;
                        case 'm': stud_mod(headptr);   break;
                        case 'v': stud_save(headptr);  break;
                        case 'e': stud_exit(&headptr); exit(1);
                        case 't': stud_sort(headptr);  break;
                        case 'l': stud_del_all(&headptr); break;
                        case 'r': stud_rev_list(&headptr); break;
                        default:  printf("invalid option! enter again\n");
                }
        }
}

void stud_rev_list(student **headptr)
{
        if(*headptr == 0)
        {
                printf("no records present\n");
                return;
        }

        int c = 0;
        student *ptr = *headptr;

        while(ptr)
        {
                c++;
                ptr = ptr->next;
        }

        if(c > 1)
        {
                student **a = malloc(sizeof(student *) * c);
                student *t = *headptr;
                int i = 0;

                while(t)
                {
                        a[i++] = t;
                        t = t->next;
                }

                for(i = c - 1; i > 0; i--)
                        a[i]->next = a[i-1];

                a[0]->next = 0;
                *headptr = a[c-1];
                free(a);
        }
}

void stud_del_all(student **ptr)
{
        student *del = *ptr;

        while(del)
        {
                *ptr = del->next;
                free(del);
                del = *ptr;
        }

        printf("deleted all the records successfully\n");
        c = 0;
}

void stud_sort(student *ptr)
{
        if(ptr == 0)
        {
                printf("no records present\n");
                return;
        }

        char op;
        printf("Enter\n");
        printf("n/N: sort with name\n");
        printf("p/P: sort with percentage\n");
        scanf(" %c", &op);
        op |= 1 << 5;

        student *p1 = ptr, *p2, t;

        if(op == 'n')
        {
                for(p1 = ptr; p1 != NULL; p1 = p1->next)
                {
                        for(p2 = p1->next; p2 != NULL; p2 = p2->next)
                        {
                                if(strcmp(p1->name, p2->name) > 0)
                                {
                                        t.rollno = p1->rollno;
                                        t.percentage = p1->percentage;
                                        strcpy(t.name, p1->name);

                                        p1->rollno = p2->rollno;
                                        p1->percentage = p2->percentage;
                                        strcpy(p1->name, p2->name);

                                        p2->rollno = t.rollno;
                                        p2->percentage = t.percentage;
                                        strcpy(p2->name, t.name);
                                }
                        }
                }
        }
        else if(op == 'p')
        {
                for(p1 = ptr; p1 != NULL; p1 = p1->next)
                {
                        for(p2 = p1->next; p2 != NULL; p2 = p2->next)
                        {
                                if(p1->percentage > p2->percentage)
                                {
                                        t.rollno = p1->rollno;
                                        t.percentage = p1->percentage;
                                        strcpy(t.name, p1->name);

                                        p1->rollno = p2->rollno;
                                        p1->percentage = p2->percentage;
                                        strcpy(p1->name, p2->name);

                                        p2->rollno = t.rollno;
                                        p2->percentage = t.percentage;
                                        strcpy(p2->name, t.name);
                                }
                        }
                }
        }
        else
                printf("invalid option!\n");
}

void stud_exit(student **ptr)
{
        char op;
        printf("Enter\n");
        printf("S/s: save and exit\n");
        printf("E/e: exit without saving\n");
        scanf(" %c", &op);
        op |= 1 << 5;

        if(op == 's')
                stud_save(*ptr);
        else if(op != 'e')
        {
                printf("invalid option\n");
                return;
        }

        student *del = *ptr;

        while(del)
        {
                *ptr = del->next;
                free(del);
                del = *ptr;
        }

        return;
}

void stud_save(student *ptr)
{
        FILE *fp = fopen("student.dat", "w");

        if(fp == 0)
        {
                printf("file not open\n");
                return;
        }

        while(ptr)
        {
                fprintf(fp, "%d %s %f\n", ptr->rollno, ptr->name, ptr->percentage);
                ptr = ptr->next;
        }

        fclose(fp);
        printf("Data saved successfully.\n");
}

void stud_mod(student *headptr)
{
        student *ptr = headptr;

        if(ptr == 0)
        {
                printf("no records present\n");
                return;
        }

        char op;
        int num;

        printf("Enter which record to search for modification:\n");
        printf("r/R: to search a rollno\n");
        printf("n/N: to search a name\n");
        printf("p/P: percentage based\n");
        scanf(" %c", &op);
        op |= 1 << 5;

        if(op == 'r')
        {
                printf("Enter roll no:\n");
                scanf("%d", &num);

                while(ptr)
                {
                        if(ptr->rollno == num)
                        {
                                printf("Enter new name and percentage:\n");
                                scanf("%s %f", ptr->name, &ptr->percentage);
                                return;
                        }
                        ptr = ptr->next;
                }
                printf("invalid roll no\n");
        }
        else if(op == 'n')
        {
                char name[30];
                int i = 0;
                student *namenode;

                printf("Enter name:\n");
                scanf("%s", name);

                while(ptr)
                {
                        if(strcmp(ptr->name, name) == 0)
                        {
                                printf("%d %s %f\n", ptr->rollno, ptr->name, ptr->percentage);
                                namenode = ptr;
                                i++;
                        }
                        ptr = ptr->next;
                }

                if(i == 0)
                        printf("invalid name\n");
                else if(i == 1)
                {
                        printf("Enter new name and percentage:\n");
                        scanf("%s %f", namenode->name, &namenode->percentage);
                }
                else
                {
                        ptr = headptr;
                        printf("Multiple records found with the same name.\nEnter roll number to search:\n");
                        scanf("%d", &num);

                        while(ptr)
                        {
                                if(ptr->rollno == num)
                                {
                                        printf("Enter new name and percentage:\n");
                                        scanf("%s %f", ptr->name, &ptr->percentage);
                                        return;
                                }
                                ptr = ptr->next;
                        }
                        printf("invalid roll no\n");
                }
        }
        else if(op == 'p')
        {
                float percentage;
                int i = 0;
                student *percentagenode;

                printf("Enter percentage:\n");
                scanf("%f", &percentage);

                while(ptr)
                {
                        if(ptr->percentage == percentage)
                        {
                                printf("%d %s %f\n", ptr->rollno, ptr->name, ptr->percentage);
                                percentagenode = ptr;
                                i++;
                        }
                        ptr = ptr->next;
                }

                if(i == 0)
                        printf("invalid percentage\n");
                else if(i == 1)
                {
                        printf("Enter new name and percentage:\n");
                        scanf("%s %f", percentagenode->name, &percentagenode->percentage);
                }
                else
                {
                        ptr = headptr;
                        printf("Multiple records found with the same percentage.\n");
                        printf("Enter roll number to search:\n");
                        scanf("%d", &num);

                        while(ptr)
                        {
                                if(ptr->rollno == num)
                                {
                                        printf("Enter new name and percentage:\n");
                                        scanf("%s %f", ptr->name, &ptr->percentage);
                                        return;
                                }
                                ptr = ptr->next;
                        }
                        printf("invalid roll no\n");
                }
        }
}

void stud_del(student **ptr)
{
        if(*ptr == 0)
        {
                printf("no records present\n");
                return;
        }

        char op;
        student *del = *ptr, *prev;

        printf("r/R: based on roll no\n");
        printf("n/N: based on name\n");
        scanf(" %c", &op);
        op |= 1 << 5;

        if(op == 'r')
        {
                int num;
                printf("enter roll no to delete:\n");
                scanf("%d", &num);

                if(del->rollno == num)
                {
                        *ptr = del->next;
                        free(del);
                        return;
                }
                else
                {
                        while(del)
                        {
                                if(del->rollno == num)
                                {
                                        prev->next = del->next;
                                        free(del);
                                        return;
                                }
                                prev = del;
                                del = del->next;
                        }
                }
                printf("record not found\n");
        }
        else if(op == 'n')
        {
                char name[30];
                int i = 0;
                student *delprev, *delnode;

                printf("Enter name to delete:\n");
                scanf("%s", name);

                while(del)
                {
                        if(strcmp(del->name, name) == 0)
                        {
                                printf("%d %s %f\n", del->rollno, del->name, del->percentage);
                                i++;
                                delnode = del;
                        }
                        else if(i == 0)
                                delprev = del;
                        del = del->next;
                }

                if(i == 0)
                        printf("record not found\n");
                else if(i == 1)
                {
                        printf("Do you want to delete this record?\ny/Y: yes\nn/N: no\n");
                        scanf(" %c", &op);
                        op |= 1 << 5;

                        if(op == 'y')
                        {
                                if(delnode == *ptr)
                                        *ptr = delnode->next;
                                else
                                        delprev->next = delnode->next;
                                free(delnode);
                        }
                        else if(op == 'n')
                                return;
                        else
                                printf("wrong option\n");
                }
                else
                {
                        int num;
                        printf("Multiple records found with the same name.\nEnter roll number to delete:\n");
                        scanf("%d", &num);
                        del = *ptr;

                        if(del->rollno == num)
                                *ptr = del->next;
                        else
                        {
                                while(del)
                                {
                                        if(del->rollno == num)
                                        {
                                                prev->next = del->next;
                                                break;
                                        }
                                        prev = del;
                                        del = del->next;
                                }
                        }
                        free(del);
                }
        }
}

void stud_add(student **ptr)
{
        student *new = malloc(sizeof(student));

        printf("Enter name and percentage:\n");
        scanf("%s %f", new->name, &new->percentage);

        student *p1 = *ptr, *p2, t;

        for(p1 = *ptr; p1 != NULL; p1 = p1->next)
        {
                for(p2 = p1->next; p2 != NULL; p2 = p2->next)
                {
                        if(p1->rollno > p2->rollno)
                        {
                                t.rollno = p1->rollno;
                                t.percentage = p1->percentage;
                                strcpy(t.name, p1->name);

                                p1->rollno = p2->rollno;
                                p1->percentage = p2->percentage;
                                strcpy(p1->name, p2->name);

                                p2->rollno = t.rollno;
                                p2->percentage = t.percentage;
                                strcpy(p2->name, t.name);
                        }
                }
        }

        if(*ptr == 0 || (*ptr)->rollno != 1)
        {
                new->next = *ptr;
                *ptr = new;
                new->rollno = 1;
        }
        else
        {
                student *last = *ptr;

                while(last->next && ((last->rollno + 1) == (last->next->rollno)))
                        last = last->next;

                new->next = last->next;
                last->next = new;
                new->rollno = last->rollno + 1;
        }
}

void stud_show(student *ptr)
{
        system("clear");

        if(ptr == 0)
        {
                printf("no records present\n");
                return;
        }

        printf("STUDENT DATA:\n-------------\n");

        while(ptr)
        {
                printf("%d %s %f\n", ptr->rollno, ptr->name, ptr->percentage);
                ptr = ptr->next;
        }

        printf("\n");
}
