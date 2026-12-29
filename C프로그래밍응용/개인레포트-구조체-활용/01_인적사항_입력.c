#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>

struct Person
{
    char name[50];
    int age;
};

int main()
{
    printf("[컴퓨터공학과, 김민철, 20230822]\n");
    printf("\n");

    struct Person people[10];
    int count = 0;

    for (int i = 0; i < 10; i++)
    {
        printf("---------------------------\n입력을 그만두려면 나이에 -1을 입력하시오.\n");
        printf("이름: ");
        scanf("%s", people[i].name);
        printf("나이: ");
        scanf("%d", &people[i].age);
        printf("---------------------------\n");
        printf("\n");
        if (people[i].age == -1)
        {
            break;
        }

        count++;
    }

    printf("\n입력된 정보:\n");

    for (int i = 0; i < count; i++)
    {
        printf("이름: %s, 나이: %d\n", people[i].name, people[i].age);
    }

    return 0;
}
