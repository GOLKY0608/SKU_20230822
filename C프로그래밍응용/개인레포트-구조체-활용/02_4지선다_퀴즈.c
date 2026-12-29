#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#define SIZE 100

struct QUESTION {
    char question[SIZE];
    char item1[SIZE];
    char item2[SIZE];
    char item3[SIZE];
    char item4[SIZE];
    int solution;
};

struct QUESTION bank[100] = {
    {"임베디드 장치에 가장 적합한 프로그래밍 언어는?", "1. Python", "2. Java", "3. C", "4. JavaScript", 3},
    {"서로 다른 자료형을 모을 수 있는 구조는?", "1. 배열", "2. 변수", " 3. 구조체", "4. 포인터", 3},
    {"TCP와 UDP 프로토콜 중 어떤 프로토콜이 연결 지향적이고 안정성을 제공하는가?", "1. TCP", "2. UDP", "3. HTTP", "4. IP", 1},
    {"SQL에서 \'SELECT\'는 무엇을 수행하는데 사용되는가?", "1. 데이터 삽입", "2. 데이터 삭제", "3. 데이터 조회", "4. 데이터 업데이트", 3},
    {"HTML, CSS 및 JavaScript 중 어떤 언어가 웹 페이지의 디자인을 제어하는 데 사용되는가?", "1. HTML", "2. CSS", "3. JavaScript", "4. 모두", 2},
    {"Big O 표기법에서 \'O(n)\'는 무엇을 나타내는가?", "1. 선형 시간 복잡도", "2. 로그 시간 복잡도", "3. 지수 시간 복잡도", "4. 상수 시간 복잡도", 1},
    {"운영 체제의 주요 역할 중 하나는 무엇인가?", "1. 웹 개발", "2. 파일 관리", "3. 음악 재생", "4. 게임 실행", 2},
    {"C++에서 \'cout\'과 \'cin\'을 위해 사용되는가?", "1. 문자열 처리", "2. 파일 입출력", "3. 표준 입출력", "4. 그래픽 처리", 3},
    {"데이터베이스에서 \'SQL\'은 무엇을 나타내는가?", "1. 표준 쿼리 언어", "2. 분산 파일 시스템", "3. 그래픽 디자인 언어", "4. 소프트웨어 개발 도구", 1},
    {"이진 검색(Binary Search) 알고리즘은 무엇을 찾기 위해 사용되는가?", "1. 최단 경로", "2. 최대값", "3. 중간 값", "4. 두 점 사이의 거리", 3},
    {"getchar() 함수의 헤더 파일은 무엇인가?", "1. <stdoi.h>", "2. <conio.h>", "3. <string.h>", "4. <stdio.h>", 4},
    {"프로세스(Process)는 무엇을 나타내는가?", "1. 실제 파일", "2. 메모리 위치", "3. 실행 중인 프로그램", "4. 논리적 블록", 3}
};

int main()
{
    printf("[컴퓨터공학과, 김민철, 20230822]\n");
    printf("\n");

    int select, i;
    int correctCount = 0;
    int numQuestions = sizeof(bank) / sizeof(bank[0]);
    int* usedQuestions = (int*)malloc(numQuestions * sizeof(int));
    for (i = 0; i < 12; i++)
    {
        usedQuestions[i] = 0;
    }

    srand((unsigned)time(NULL));

    for (i = 0; i < 12; i++)
    {
        int randomIndex;
        do
        {
            randomIndex = rand() % 12;
        } while (usedQuestions[randomIndex]);

        usedQuestions[randomIndex] = 1;

        printf("%s\n", bank[randomIndex].question);
        printf("%s   ", bank[randomIndex].item1);
        printf("%s   ", bank[randomIndex].item2);
        printf("%s   ", bank[randomIndex].item3);
        printf("%s   ", bank[randomIndex].item4);
        while (1)
        {
            printf("\/\/ 답을 선택하시오(1~4): ");
            scanf("%d", &select);
            if (select < 1 || select > 4)
            {
                printf("1부터 4사이의 값을 입력하시오.\n");
            }
            else
            {
                break;
            }
        }

        if (select == bank[randomIndex].solution)
        {
            printf("맞았습니다.\n\n");
            correctCount++;
        }
        else
        {
            printf("틀렸습니다.\n\n");
        }
    }
    printf("맞춘 문제 수: %d / %d\n", correctCount, 12);

    free(usedQuestions);

    return 0;
}
