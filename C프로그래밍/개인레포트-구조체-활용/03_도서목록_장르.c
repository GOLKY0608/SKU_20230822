#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <string.h>
#define MAX_BOOK 4

enum Genre {
    COMIC,
    SF,
    DOCU,
    DRAMA
};

struct Book {
    char title[100];
    char author[100];
    enum Genre genre;
};

int main()
{
    printf("[컴퓨터공학과, 김민철, 20230822]\n");
    printf("\n");

    struct Book library[MAX_BOOK];
    int index = 0;
    for (int i = 0; i < MAX_BOOK; i++)
    {
        printf("도서 제목: ");
        scanf(" %[^\n]", library[index].title);

        printf("저자: ");
        scanf(" %[^\n]", library[index].author);

        int genreChoice;
        printf("장르 (0: COMIC, 1: SF, 2: DOCU, 3: DRAMA)(-1을 입력하면 종료): ");
        scanf("%d", &genreChoice);

        printf("------------------\n");

        if (genreChoice == -1)
        {
            break;
        }

        if (genreChoice >= 0 && genreChoice <= 3)
        {
            library[index].genre = (enum Genre)genreChoice;
            index++;
        }
        else
        {
            printf("유효한 장르를 선택해주세요 (0에서 3 사이).\n");
        }
    }

    printf("\n도서 목록\n");

    for (int i = 0; i < index; i++)
    {
        printf("도서 제목: %s\n", library[i].title);
        printf("저자: %s\n", library[i].author);

        const char* genreStr = NULL;
        switch (library[i].genre)
        {
        case COMIC:
            genreStr = "COMIC";
            break;
        case SF:
            genreStr = "SF";
            break;
        case DOCU:
            genreStr = "DOCU";
            break;
        case DRAMA:
            genreStr = "DRAMA";
            break;
        default:
            genreStr = "알 수 없음";
        }
        printf("장르: %s\n\n", genreStr);
    }

    return 0;
}
