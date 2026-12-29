#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <windows.h>

void begin_reveal_empty(char board_origin[10][10], char board_select[10][10], int x, int y) // 초급 난이도 빈칸 연쇄적으로 뚫는 함수
{
    if (x < 0 || x >= 10 || y < 0 || y >= 10 || board_select[y][x] != 'o')
    {
        return;
    }
    board_select[y][x] = board_origin[y][x];
    if (board_origin[y][x] == '0')
    {
        for (int i = -1; i <= 1; i++)
        {
            for (int j = -1; j <= 1; j++)
            {
                begin_reveal_empty(board_origin, board_select, x + j, y + i);
            }
        }
    }
}

void mid_reveal_empty(char board_origin[18][18], char board_select[18][18], int x, int y) // 중급 난이도 빈칸 연쇄적으로 뚫는 함수
{
    if (x < 0 || x >= 18 || y < 0 || y >= 18 || board_select[y][x] != 'o')
    {
        return;
    }
    board_select[y][x] = board_origin[y][x];
    if (board_origin[y][x] == '0')
    {
        for (int i = -1; i <= 1; i++)
        {
            for (int j = -1; j <= 1; j++)
            {
                mid_reveal_empty(board_origin, board_select, x + j, y + i);
            }
        }
    }
}

void hard_reveal_empty(char board_origin[24][24], char board_select[24][24], int x, int y) // 고급 난이도 빈칸 연쇄적으로 뚫는 함수
{
    if (x < 0 || x >= 24 || y < 0 || y >= 24 || board_select[y][x] != 'o')
    {
        return;
    }
    board_select[y][x] = board_origin[y][x];
    if (board_origin[y][x] == '0')
    {
        for (int i = -1; i <= 1; i++)
        {
            for (int j = -1; j <= 1; j++)
            {
                hard_reveal_empty(board_origin, board_select, x + j, y + i);
            }
        }
    }
}


void beginner_level() // 10 * 10 -- 10
{
    char board_origin[10][10] = { NULL, }; // 랜덤적인 위치에 폭탄이 설치되어있는 board
    char board_select[10][10] = { NULL, }; // 사용자가 원하는 기능을 수행하는 board
    int x, y;     // y = 열, x = 행
    int K;        // 깃발 or 깃발 제거 or 빈칸 선택 or 답지 확인 변수
    int sum = 48; // 아스키코드; 0
    int mine_sum = 0; // 폭탄 개수
    int flag_count = 0; // 깃발 개수
    int limit = 0;

    srand(time(NULL)); // 배열 안에 랜덤으로 폭탄 설치

    for (int i = 0; i < 10; i++)
    {
        for (int j = 0; j < 10; j++)
        {
            board_origin[i][j] = 'o';
        }
    }
    for (int i = 0; i < 10; i++)
    {
        for (int j = 0; j < 10; j++)
        {
            board_select[i][j] = 'o';
        }
    }

    while (mine_sum < 10)
    {
        x = rand() % 10;
        y = rand() % 10;

        if (board_origin[y][x] == 'B')
        {
            continue;
        }
        else
        {
            board_origin[y][x] = 'B';
            mine_sum++;
        }
    }

    for (int p = 0; p < 10; p++)
    {
        for (int q = 0; q < 10; q++)
        {
            for (int i = 1; i >= -1; i--)
            {
                for (int j = 1; j >= -1; j--)
                {
                    if (board_origin[p - i][q - j] == 'B' && q - j < 10 && q - j > -1 && board_origin[p][q] != 'B')
                    {
                        sum++;
                    }
                }
            }
            if (board_origin[p][q] != 'B')
            {
                board_origin[p][q] = sum;
            }
            sum = 48;
        }
    }
    printf("   ");

    for (int j = 1; j <= 10; j++)
    {
        printf("|%2d|", j);
    }
    printf("\n");

    for (int i = 0; i < 10; i++)
    {
        printf(" %2d|", i + 1);

        for (int j = 0; j < 10; j++)
        {
            printf(" %c  ", board_origin[i][j]);
        }
        printf("\n");
    }

printf("\n-------------------------------------------------------------------\n\n");

    system("cls"); // 답지 날리기

    while (1)
    {
        printf("   ");

        for (int j = 1; j <= 10; j++)
        {
            printf("|%2d ", j);
        }
        printf("\n");

        for (int i = 0; i < 10; i++)
        {
            printf(" %2d|", i + 1);

            for (int j = 0; j < 10; j++)
            {
                printf(" %c  ", board_select[i][j]);
            }
            printf("\n");
        }

        if (flag_count == 10)
        {
            for (int i = 0; i < 10; i++)
            {
                for (int j = 0; j < 10; j++)
                {
                    if (board_select[i][j] == 'P')
                    {
                        if (board_origin[i][j] != "B")
                        {
                            break;
                        }
                    }
                }
            }
            printf("         축하합니다.         \n모든 지뢰의 위치를 알아냈습니다.\n");
            printf("   ");

            for (int j = 1; j <= 10; j++)
            {
                printf("|%2d|", j);
            }
            printf("\n");
            for (int i = 0; i < 10; i++)
            {
                printf(" %2d|", i + 1);

                for (int j = 0; j < 10; j++)
                {
                    printf(" %c  ", board_origin[i][j]);
                }
                printf("\n");
            }
            break;
        }

        printf("깃발을 놓을지 빈칸을 뚫을지 선택하세요.(1. 깃발 // 2. 깃발 취소 // 3. 빈칸 // 4. 답지 보기): ");
        scanf("%d", &K);

        if (K == 1)
        {
            if (flag_count == 10)
            {
                printf("깃발의 개수가 모자랍니다.\n");
                continue;
            }
            printf("가로축을 입력하세요: ");
            scanf("%d", &x);
            printf("세로축을 입력하세요: ");
            scanf("%d", &y);

            if ((x < 1 || x > 10) || (y < 1 || y > 10))
            {
                printf("1부터 10사이의 값을 입력하세요.\n");
                continue;
            }
            x--;
            y--;

            if (board_select[y][x] >= 48 && board_select[y][x] <= 57 || board_select[y][x] == 'P')
            {
                printf("다시 선택하세요.\n");
            }

            else
            {
                board_select[y][x] = 'P';
                flag_count++;
            }
        }

        if (K == 2)
        {
            printf("가로축을 입력하세요: ");
            scanf("%d", &x);
            printf("세로축을 입력하세요: ");
            scanf("%d", &y);

            if ((x < 1 || x > 10) || (y < 1 || y > 10))
            {
                printf("1부터 10사이의 값을 입력하세요.\n");
                continue;
            }
            x--;
            y--;

            if (board_select[y][x] >= 48 && board_select[y][x] <= 57 || board_select[y][x] != 'P')
            {
                printf("다시 선택하세요.\n");
            }

            else
            {
                board_select[y][x] = 'o';
                flag_count--;
            }
        }

        else if (K == 3)
        {
            printf("가로축을 입력하세요: ");
            scanf("%d", &x);
            printf("세로축을 입력하세요: ");
            scanf("%d", &y);

            if ((x < 1 || x > 10) || (y < 1 || y > 10))
            {
                printf("1부터 10사이의 값을 입력하세요.\n");
                continue;
            }
            x--;
            y--;

            if ((board_select[y][x] >= 48 && board_select[y][x] <= 57) || board_select[y][x] == 'P' || (board_select[y][x] >= 0 && board_select[y][x] <= 8))
            {
                printf("다시 선택하세요.\n");
            }

            else if (board_origin[y][x] == 'B') // 폭탄이 있는 칸을 누를 경우
            {
                printf("폭탄을 선택했습니다.\n");
                printf("   ");

                for (int j = 1; j <= 10; j++)
                {
                    printf("|%2d|", j);
                }
                printf("\n");

                for (int i = 0; i < 10; i++)
                {
                    printf(" %2d|", i + 1);

                    for (int j = 0; j < 10; j++)
                    {
                        printf(" %c  ", board_origin[i][j]);
                    }
                    printf("\n");
                }
                break;
            }

            else // 연쇄적으로 빈칸 뚫기
            {
                begin_reveal_empty(board_origin, board_select, x, y);
            }
            system("cls"); // 맵 새로 그리기
        }

        else if (K == 4)
        {
            printf("   ");

            for (int j = 1; j <= 10; j++)
            {
                printf("|%2d|", j);
            }
            printf("\n");

            for (int i = 0; i < 10; i++)
            {
                printf(" %2d|", i + 1);

                for (int j = 0; j < 10; j++)
                {
                    printf(" %c  ", board_origin[i][j]);
                }
                printf("\n");
            }
            printf("\n");
        }
    }
}

void intermediate_level() // 18 * 18 --- 40
{
    char board_origin[18][18] = { NULL, }; // 랜덤적인 위치에 폭탄이 설치되어있는 board
    char board_select[18][18] = { NULL, }; // 사용자가 원하는 기능을 수행하는 board
    int x, y;     // y = 열, x = 행
    int K;        // 깃발 or 깃발 제거 or 빈칸 선택 or 답지 확인 변수
    int sum = 48; // 아스키코드; 0
    int mine_sum = 0; // 폭탄 개수
    int flag_count = 0; //깃발 개수
    int limit = 0;
    srand(time(NULL)); // 배열 안에 랜덤으로 폭탄 설치

    for (int i = 0; i < 18; i++)
    {
        for (int j = 0; j < 18; j++)
        {
            board_origin[i][j] = 'o';
        }
    }
    for (int i = 0; i < 18; i++)
    {
        for (int j = 0; j < 18; j++)
        {
            board_select[i][j] = 'o';
        }
    }

    while (mine_sum < 40)
    {
        x = rand() % 18;
        y = rand() % 18;

        if (board_origin[y][x] == 'B')
        {
            continue;
        }

        else
        {
            board_origin[y][x] = 'B';
            mine_sum++;
        }
    }

    for (int p = 0; p < 18; p++)
    {
        for (int q = 0; q < 18; q++)
        {
            for (int i = 1; i >= -1; i--)
            {
                for (int j = 1; j >= -1; j--)
                {
                    if (board_origin[p - i][q - j] == 'B' && q - j < 18 && q - j > -1 && board_origin[p][q] != 'B')
                    {
                        sum++;
                    }
                }
            }
            if (board_origin[p][q] != 'B')
            {
                board_origin[p][q] = sum;
            }
            sum = 48;
        }
    }
    printf("   ");

    for (int j = 1; j <= 18; j++)
    {
        printf("|%2d|", j);
    }
    printf("\n");

    for (int i = 0; i < 18; i++)
    {
        printf(" %2d|", i + 1);

        for (int j = 0; j < 18; j++)
        {
            printf(" %c  ", board_origin[i][j]);
        }
        printf("\n");
    }

printf("\n-------------------------------------------------------------------\n\n");

    system("cls"); // 답지 날리기

    while (1)
    {
        printf("   ");

        for (int j = 1; j <= 18; j++)
        {
            printf("|%2d ", j);
        }
        printf("\n");

        for (int i = 0; i < 18; i++)
        {
            printf(" %2d|", i + 1);

            for (int j = 0; j < 18; j++)
            {
                printf(" %c  ", board_select[i][j]);
            }
            printf("\n");
        }

        if (flag_count == 40)
        {
            for (int i = 0; i < 18; i++)
            {
                for (int j = 0; j < 18; j++)
                {
                    if (board_select[i][j] == 'P')
                    {
                        if (board_origin[i][j] != "B")
                        {
                            break;
                        }
                    }
                }
            }
            printf("         축하합니다.         \n모든 지뢰의 위치를 알아냈습니다.\n");
            printf("   ");

            for (int j = 1; j <= 18; j++)
            {
                printf("|%2d|", j);
            }
            printf("\n");
            for (int i = 0; i < 18; i++)
            {
                printf(" %2d|", i + 1);

                for (int j = 0; j < 18; j++)
                {
                    printf(" %c  ", board_origin[i][j]);
                }
                printf("\n");
            }
            break;
        }

        printf("깃발을 놓을지 빈칸을 뚫을지 선택하세요.(1. 깃발 // 2. 깃발 취소 // 3. 빈칸 // 4. 답지 보기): ");
        scanf("%d", &K);

        if (K == 1)
        {
            if (flag_count == 40)
            {
                printf("깃발의 개수가 모자랍니다.\n");
                continue;
            }

            printf("가로축을 입력하세요: ");
            scanf("%d", &x);
            printf("세로축을 입력하세요: ");
            scanf("%d", &y);

            if ((x < 1 || x > 18) || (y < 1 || y > 18))
            {
                printf("1부터 18사이의 값을 입력하세요.\n");
                continue;
            }
            x--;
            y--;
            if (board_select[y][x] >= 48 && board_select[y][x] <= 57 || board_select[y][x] == 'P')
            {
                printf("다시 선택하세요.\n");
            }

            else
            {
                board_select[y][x] = 'P';
                flag_count++;
            }
        }

        if (K == 2)
        {
            printf("가로축을 입력하세요: ");
            scanf("%d", &x);
            printf("세로축을 입력하세요: ");
            scanf("%d", &y);

            if ((x < 1 || x > 18) || (y < 1 || y > 18))
            {
                printf("1부터 10사이의 값을 입력하세요.\n");
                continue;
            }
            x--;
            y--;

            if (board_select[y][x] >= 48 && board_select[y][x] <= 57 || board_select[y][x] != 'P')
            {
                printf("다시 선택하세요.\n");
            }

            else
            {
                board_select[y][x] = 'o';
                flag_count--;
            }
        }

        else if (K == 3)
        {
            printf("가로축을 입력하세요: ");
            scanf("%d", &x);
            printf("세로축을 입력하세요: ");
            scanf("%d", &y);

            if ((x < 1 || x > 18) || (y < 1 || y > 18))
            {
                printf("1부터 18사이의 값을 입력하세요.\n");
                continue;
            }
            x--;
            y--;

            if ((board_select[y][x] >= 48 && board_select[y][x] <= 57) || board_select[y][x] == 'P' || (board_select[y][x] >= 0 && board_select[y][x] <= 8))
            {
                printf("다시 선택하세요.\n");
            }

            else if (board_origin[y][x] == 'B') // 폭탄이 있는 칸을 누를 경우
            {
                printf("폭탄을 선택했습니다.\n");
                printf("   ");

                for (int j = 1; j <= 18; j++)
                {
                    printf("|%2d|", j);
                }
                printf("\n");

                for (int i = 0; i < 18; i++)
                {
                    printf(" %2d|", i + 1);
                    for (int j = 0; j < 18; j++)
                    {
                        printf(" %c  ", board_origin[i][j]);
                    }
                    printf("\n");
                }
                break;
            }

            else // 연쇄적으로 빈칸 뚫기
            {
                mid_reveal_empty(board_origin, board_select, x, y);
            }
            system("cls"); // 맵 새로 그리기
        }

        else if (K == 4)
        {
            printf("   ");

            for (int j = 1; j <= 18; j++)
            {
                printf("|%2d|", j);
            }
            printf("\n");

            for (int i = 0; i < 18; i++)
            {
                printf(" %2d|", i + 1);

                for (int j = 0; j < 18; j++)
                {
                    printf(" %c  ", board_origin[i][j]);
                }
                printf("\n");
            }
            printf("\n");
        }
    }
}

void high_level() // 24 * 24  --- 99
{
    char board_origin[24][24] = { NULL, }; // 랜덤적인 위치에 폭탄이 설치되어있는 board
    char board_select[24][24] = { NULL, }; // 사용자가 원하는 기능을 수행하는 board
    int x, y;     // y = 열, x = 행
    int K;        // 깃발 or 깃발 제거 or 빈칸 선택 or 답지 확인 변수
    int sum = 48; // 아스키코드; 0
    int mine_sum = 0; // 폭탄 개수
    int flag_count = 0; // 깃발 개수
    int limit = 0;
    srand(time(NULL)); // 배열 안에 랜덤으로 폭탄 설치

    for (int i = 0; i < 24; i++)
    {
        for (int j = 0; j < 24; j++)
        {
            board_origin[i][j] = 'o';
        }
    }
    for (int i = 0; i < 24; i++)
    {
        for (int j = 0; j < 24; j++)
        {
            board_select[i][j] = 'o';
        }
    }

    while (mine_sum < 99)
    {
        x = rand() % 24;
        y = rand() % 24;

        if (board_origin[y][x] == 'B')
        {
            continue;
        }

        else
        {
            board_origin[y][x] = 'B';
            mine_sum++;
        }
    }

    for (int p = 0; p < 24; p++)
    {
        for (int q = 0; q < 24; q++)
        {
            for (int i = 1; i >= -1; i--)
            {
                for (int j = 1; j >= -1; j--)
                {
                    if (board_origin[p - i][q - j] == 'B' && q - j < 24 && q - j > -1 && board_origin[p][q] != 'B')
                    {
                        sum++;
                    }
                }
            }
            if (board_origin[p][q] != 'B')
            {
                board_origin[p][q] = sum;
            }
            sum = 48;
        }
    }
    printf("   ");

    for (int j = 1; j <= 24; j++)
    {
        printf("|%2d|", j);
    }
    printf("\n");

    for (int i = 0; i < 24; i++)
    {
        printf(" %2d|", i + 1);

        for (int j = 0; j < 24; j++)
        {
            printf(" %c  ", board_origin[i][j]);
        }
        printf("\n");
    }

printf("\n-------------------------------------------------------------------\n\n");

    system("cls"); // 답지 날리기

    while (1)
    {
        printf("   ");

        for (int j = 1; j <= 24; j++)
        {
            printf("|%2d ", j);
        }
        printf("\n");

        for (int i = 0; i < 24; i++)
        {
            printf(" %2d|", i + 1);

            for (int j = 0; j < 24; j++)
            {
                printf(" %c  ", board_select[i][j]);
            }
            printf("\n");
        }
        if (flag_count == 99)
        {
            for (int i = 0; i < 24; i++)
            {
                for (int j = 0; j < 24; j++)
                {
                    if (board_select[i][j] == 'P')
                    {
                        if (board_origin[i][j] != "B")
                        {
                            break;
                        }
                    }
                }
            }
            printf("         축하합니다.         \n모든 지뢰의 위치를 알아냈습니다.\n");
            printf("   ");

            for (int j = 1; j <= 24; j++)
            {
                printf("|%2d|", j);
            }
            printf("\n");

            for (int i = 0; i < 24; i++)
            {
                printf(" %2d|", i + 1);

                for (int j = 0; j < 24; j++)
                {
                    printf(" %c  ", board_origin[i][j]);
                }
                printf("\n");
            }
            break;
        }
        printf("깃발을 놓을지 빈칸을 뚫을지 선택하세요.(1. 깃발 // 2. 깃발 취소 // 3. 빈칸 // 4. 답지 보기): ");
        scanf("%d", &K);

        if (K == 1)
        {
            if (flag_count == 99)
            {
                printf("깃발의 개수가 모자랍니다.\n");
                continue;
            }

            printf("가로축을 입력하세요: ");
            scanf("%d", &x);
            printf("세로축을 입력하세요: ");
            scanf("%d", &y);

            if ((x < 1 || x > 24) || (y < 1 || y > 24))
            {
                printf("1부터 24사이의 값을 입력하세요.\n");
                continue;
            }
            x--;
            y--;

            if (board_select[y][x] >= 48 && board_select[y][x] <= 57 || board_select[y][x] == 'P')
            {
                printf("다시 선택하세요.\n");
            }

            else
            {
                board_select[y][x] = 'P';
                flag_count++;
            }
        }

        if (K == 2)
        {
            printf("가로축을 입력하세요: ");
            scanf("%d", &x);
            printf("세로축을 입력하세요: ");
            scanf("%d", &y);

            if ((x < 1 || x > 18) || (y < 1 || y > 24))
            {
                printf("1부터 10사이의 값을 입력하세요.\n");
                continue;
            }
            x--;
            y--;

            if (board_select[y][x] >= 48 && board_select[y][x] <= 57 || board_select[y][x] != 'P')
            {
                printf("다시 선택하세요.\n");
            }

            else
            {
                board_select[y][x] = 'o';
                flag_count--;
            }
        }

        else if (K == 3)
        {
            printf("가로축을 입력하세요: ");
            scanf("%d", &x);
            printf("세로축을 입력하세요: ");
            scanf("%d", &y);

            if ((x < 1 || x > 24) || (y < 1 || y > 24))
            {
                printf("1부터 24사이의 값을 입력하세요.\n");
                continue;
            }
            x--;
            y--;

            if ((board_select[y][x] >= 48 && board_select[y][x] <= 57) || board_select[y][x] == 'P' || (board_select[y][x] >= 0 && board_select[y][x] <= 8))
            {
                printf("다시 선택하세요.\n");
            }

            else if (board_origin[y][x] == 'B') // 폭탄이 있는 칸을 누를 경우
            {
                printf("폭탄을 선택했습니다.\n");
                printf("   ");

                for (int j = 1; j <= 24; j++)
                {
                    printf("|%2d|", j);
                }
                printf("\n");

                for (int i = 0; i < 24; i++)
                {
                    printf(" %2d|", i + 1);

                    for (int j = 0; j < 24; j++)
                    {
                        printf(" %c  ", board_origin[i][j]);
                    }
                    printf("\n");
                }
                break;
            }

            else // 연쇄적으로 빈칸 뚫기
            {
                hard_reveal_empty(board_origin, board_select, x, y);
            }
            system("cls"); // 맵 새로 그리기
        }

        else if (K == 4)
        {
            printf("   ");

            for (int j = 1; j <= 24; j++)
            {
                printf("|%2d|", j);
            }
            printf("\n");

            for (int i = 0; i < 24; i++)
            {
                printf(" %2d|", i + 1);

                for (int j = 0; j < 24; j++)
                {
                    printf(" %c  ", board_origin[i][j]);
                }
                printf("\n");
            }
            printf("\n");
        }
    }
}

int main()
{
    printf("[지뢰찾기 게임]\n");
    printf("[C프로그래밍응용]\n");
    printf("[팀명: 디버깅 오류]\n");
    printf("[팀원 학과, 학번, 이름, 역할]\n");
    printf("[컴퓨터공학과, 김도현, 20230817, 알고리즘 작성]\n");
    printf("[컴퓨터공학과, 김민철, 20230822, 팀장]\n");
    printf("[컴퓨터공학과, 김형호, 20230837, 레포트 작성]\n");
    printf("[컴퓨터공학과, 박성준, 20230842, 코드 작성]\n");
    printf("\n\n");

    int level;

    printf("난이도를 선택하세요.(1. 초급 // 2. 중급 // 3. 고급): ");
    scanf("%d", &level);

    switch (level)
    {
    case 1:
        beginner_level();
        break;

    case 2:
        intermediate_level();
        break;

    case 3:
        high_level();
        break;

    default:
        printf("올바른 숫자를 선택하세요.\n");
    }

    return 0;
}
