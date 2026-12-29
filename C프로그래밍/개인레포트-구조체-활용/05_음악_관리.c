#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <string.h>

struct song
{
    char title[100];
    char name[100];
    char location[100];
    int genre;
};

struct song s[1000] = { NULL, };

int main(void)
{
    printf("[컴퓨터공학과, 김민철, 20230822]\n");
    printf("\n");

    int add_num = 0;
    int k = 0;
    int num = 0;
    int i = 0;
    int j = 0;
    int c = 0;
    char search_t[1000] = { NULL, };
    char search_n[1000] = { NULL, };
    char copy[1000] = { NULL, };
    char NUL[1000] = { NULL, };
    char answer = { NULL };
    while (1)
    {
        printf("====================\n 1. 추가\n 2. 출력\n 3. 삭제\n 4. 종료\n====================\n");
        printf("정수값을 입력하시오 : ");
        scanf("%d", &num);
        if (num == 1)
        {
            if (add_num >= 1000)
            {
                printf("곡을 더 저장할 용량이 부족합니다. 곡을 추가하려면 다른 곡을 삭제해주세요.\n");
                i = 0;
            }
            else
            {
                while ((c = getchar()) != '\n' && c != EOF);
                printf("제목:");
                scanf("%[^\n]s", s[add_num].title);
                while ((c = getchar()) != '\n' && c != EOF);
                printf("가수:");
                scanf("%[^\n]s", s[add_num].name);
                while ((c = getchar()) != '\n' && c != EOF);
                printf("위치:");
                scanf("%[^\n]s", s[add_num].location);
                while ((c = getchar()) != '\n' && c != EOF);
                printf("장르(0: 가요 ,1: 팝, 2: 클래식, 3: 영화음악)");
                scanf("%d", &s[add_num].genre);
                if (s[add_num].genre > 3 || s[add_num].genre < 0)
                {
                    printf("다시 입력해주세요.\n");
                    printf("장르(0: 가요 ,1: 팝, 2: 클래식, 3: 영화음악)");
                    scanf("%d", &s[add_num].genre);
                }
                add_num++;
            }
        }
        else if (num == 2)
        {
            printf("곡의 제목과 가수를 입력해주세요.\n");
            while ((c = getchar()) != '\n' && c != EOF);
            printf("제목:");
            scanf("%[^\n]s", search_t);
            while ((c = getchar()) != '\n' && c != EOF);
            printf("가수:");
            scanf("%[^\n]s", search_n);
            while (1)
            {
                if (strcmp(s[i].title, search_t) == 0 && strcmp(s[i].name, search_n) == 0)
                {
                    printf("%s의 %s는 %s에 위치하고 있으며 ", s[i].name, s[i].title, s[i].location);
                    if (s[i].genre == 0)
                        printf("장르는 가요입니다.\n");
                    else if (s[i].genre == 1)
                        printf("장르는 팝입니다.\n");
                    else if (s[i].genre == 2)
                        printf("장르는 클래식입니다.\n");
                    else if (s[i].genre == 3)
                        printf("장르는 영화음악입니다.\n");
                    while ((c = getchar()) != '\n' && c != EOF);
                    break;
                }
                if (s[i].title == NULL || i >= 1000)
                {
                    printf("곡을 찾지 못했습니다.\n");
                    break;
                }
                i++;
            }
            i = 0;
        }
        else if (num == 3)
        {
            printf("곡의 제목과 가수를 입력해주세요.\n");
            while ((c = getchar()) != '\n' && c != EOF);
            printf("제목:");
            scanf("%[^\n]s", search_t);
            while ((c = getchar()) != '\n' && c != EOF);
            printf("가수:");
            scanf("%[^\n]s", search_n);
            while (1)
            {
                if (strcmp(s[i].title, search_t) == 0 && strcmp(s[i].name, search_n) == 0)
                {
                    printf("%s의 %s이며 %s에 위치하고 있는 곡이 맞습니까? (y or n)", s[i].name, s[i].title, s[i].location);
                    while ((c = getchar()) != '\n' && c != EOF);
                    scanf("%c", &answer);
                    if (answer == 'y')
                    {
                        printf("곡을 삭제합니다.\n");
                        j = i;
                        while (1)
                        {
                            strcpy(s[j].title, s[j + 1].title);
                            strcpy(s[j].name, s[j + 1].name);
                            strcpy(s[j].location, s[j + 1].location);
                            s[j].genre = s[j + 1].genre;
                            if (strcmp(s[j + 1].title, NUL) == 0)
                                break;
                            j++;
                        }
                        while ((c = getchar()) != '\n' && c != EOF);
                        strcpy(copy, NUL);
                        answer = 0;
                        i = 0;
                        j = 0;
                        add_num--;
                        break;
                    }
                    else
                    {
                        printf("삭제가 취소되었습니다.\n");
                        i = 0;
                        break;
                    }
                }
                if (s[i].title == NULL || i >= 1000)
                {
                    printf("입력이 잘못되었습니다.\n");
                    break;
                }
                i++;
            }
        }
        else if (num == 4)
        {
            printf("프로그램을 종료합니다.\n");
            break;
        }
        else
            printf("다시 입력하세요.\n");
    }

    return 0;
}
