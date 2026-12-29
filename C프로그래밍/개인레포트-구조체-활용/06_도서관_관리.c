#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <string.h>
#define MAX_BOOKS 100

struct Book{
    int bookNumber;
    char title[100];
    char author[100];
    int isAvailable;
};

struct Book library[MAX_BOOKS];
int bookCount = 0;

void findBookByNumber();
void findBookByAuthor();
void findBookByTitle();
void addNewBook();
void displayLibrarySize();
int main()
{
    printf("[컴퓨터공학과, 김민철, 20230822]\n");
    printf("\n");

    int choice = 0;

    while (choice != -1)
    {
        printf("===================================\n");
        printf("1. 도서 번호로 책 찾기\n");
        printf("2. 저자 이름으로 책 찾기\n");
        printf("3. 제목으로 책 찾기\n");
        printf("4. 새로운 책 추가\n");
        printf("5. 도서관이 소장한 도서의 수 표시\n");
        printf("===================================\n");
        printf("메뉴 중 하나를 선택하시오(-1을 입력하면 종료): ");
        scanf("%d", &choice);
        printf("\n");

        if (choice == -1)
        {
            break;
        }

        switch (choice)
        {
        case 1:
            findBookByNumber();
            break;
        case 2:
            findBookByAuthor();
            break;
        case 3:
            findBookByTitle();
            break;
        case 4:
            addNewBook();
            break;
        case 5:
            displayLibrarySize();
            break;
        default:
            printf("잘못된 선택입니다. 1부터 5사이의 값을 입력하세요.\n");
        }
        printf("\n");
    }

    return 0;
}

void findBookByNumber()
{
    int bookNumber;
    printf("도서 번호를 입력하십시오: ");
    scanf("%d", &bookNumber);

    int found = 0; // 해당 도서 번호의 책을 찾았는지 나타내기 위해 씀

    for (int i = 0; i < bookCount; i++)
    {
        if (library[i].bookNumber == bookNumber)
        {
            printf("도서 번호: %d\n", library[i].bookNumber);
            printf("제목: %s\n", library[i].title);
            printf("저자: %s\n", library[i].author);
            printf("대출 여부: %s\n", library[i].isAvailable ? "대출 가능" : "대출 중");
            found = 1;

            return;
        }
    }

    if (found == 0)
    {
        printf("해당 번호의 책을 찾을 수 없습니다.\n");
    }
}

void findBookByAuthor()
{
    char author[100];
    printf("저자 이름을 입력하십시오: ");
    scanf(" %99[^\n]", author); // 띄어쓰기를 포함한 문자열을 입력하기 위해 %99[^\n] 사용

    int found = 0; // 해당 저자의 책을 찾았는지 나타내기 위해 씀
    for (int i = 0; i < bookCount; i++)
    {
        if (strcmp(library[i].author, author) == 0)
        {
            printf("--------------------\n");
            printf("도서 번호: %d\n", library[i].bookNumber);
            printf("제목: %s\n", library[i].title);
            printf("대출 여부: %s\n", library[i].isAvailable ? "대출 가능" : "대출 중");
            found = 1;
        }
    }
    if (found == 0)
    {
        printf("해당 저자의 책을 찾을 수 없습니다.\n");
    }
}

void findBookByTitle()
{
    char title[100];
    printf("제목을 입력하십시오: ");
    scanf(" %99[^\n]", title); // 띄어쓰기를 포함한 문자열을 입력하기 위해 %99[^\n] 사용

    int found = 0; // 해당 제목의 책을 찾았는지 나타내기 위해 씀

    for (int i = 0; i < bookCount; i++)
    {
        if (strcmp(library[i].title, title) == 0)
        {
            printf("도서 번호: %d\n", library[i].bookNumber);
            printf("저자: %s\n", library[i].author);
            printf("대출 여부: %s\n", library[i].isAvailable ? "대출 가능" : "대출 중");
            found = 1;
        }
    }

    if (found == 0)
    {
        printf("해당 제목의 책을 찾을 수 없습니다.\n");
    }
}
void addNewBook()
{
    if (bookCount >= MAX_BOOKS)
    {
        printf("더 이상 책을 추가할 수 없습니다. 도서관의 용량을 초과했습니다.\n");
        printf("\n");

        return;
    }

    struct Book newBook;
    newBook.bookNumber = bookCount + 1;
    printf("도서 제목을 입력하시오: ");
    scanf(" %[^\n]", newBook.title); // 띄어쓰기를 포함한 문자열을 입력하기 위해 %[^\n] 사용
    printf("도서 저자를 입력하시오: ");
    scanf(" %[^\n]", newBook.author); // 띄어쓰기를 포함한 문자열을 입력하기 위해 %[^\n] 사용
    newBook.isAvailable = 1;

    library[bookCount] = newBook;
    bookCount++;

    printf("도서가 추가되었습니다.\n");
}

void displayLibrarySize()
{
    printf("도서관이 소장한 도서의 수: %d\n", bookCount);
}
