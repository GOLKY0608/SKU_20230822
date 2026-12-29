#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <string.h>

enum Genre
{
    COMIC,
    SF,
    DOCU,
    DRAMA
};

struct Book
{
    char title[100];
    char author[100];
    enum Genre genre;
};

int equal_author(struct Book b1, struct Book b2)
{
    return strcmp(b1.author, b2.author) == 0;
}

int main()
{
    printf("[컴퓨터공학과, 김민철, 20230822]\n");
    printf("\n");

    struct Book book1, book2;

    printf("도서 1 정보 입력\n");
    printf("도서 제목: ");
    scanf(" %[^\n]", book1.title);
    printf("저자: ");
    scanf(" %[^\n]", book1.author);
    int genreChoice;
    printf("장르 (0: COMIC, 1: SF, 2: DOCU, 3: DRAMA): ");
    scanf("%d", &genreChoice);
    book1.genre = (enum Genre)genreChoice;

    printf("\n도서 2 정보 입력\n");
    printf("도서 제목: ");
    scanf(" %[^\n]", book2.title);
    printf("저자: ");
    scanf(" %[^\n]", book2.author);
    printf("장르 (0: COMIC, 1: SF, 2: DOCU, 3: DRAMA): ");
    scanf("%d", &genreChoice);
    book2.genre = (enum Genre)genreChoice;

    int result = equal_author(book1, book2);

    if (result == 1)
    {
        printf("\n두 책의 저자가 같습니다.\n");
    }
    else
    {
        printf("\n두 책의 저자가 다릅니다.\n");
    }

    return 0;
}
