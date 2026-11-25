#include <stdio.h>
#include <stdlib.h>/* rand(),srand() */
#include <time.h>  /* time() */
#define MINES 10
#define ROWS 9 /* ROWS只在循环中用来限制不要超出棋盘 */
#define COLS 9

void init_board(char board[][COLS]) /* 函数要写在main上面 ，列数必须给，函数可省*/
{
    for (int r = 0; r < ROWS; r++) /* 第一趟：把每个格子填成 '*' */
    {
        for (int c = 0; c < COLS; c++)
        {
            board[r][c] = '*'; /* 数组刚创建时是垃圾值，必须先初始化 */
        }
    }

    int planted = 0; /* 已经埋了几颗 */

    while (planted < MINES)
    {
        int r = rand() % ROWS;
        int c = rand() % COLS;

        if (board[r][c] == 'M')
        {
            continue; /* 这格已经有雷，跳过本次，重新抽 */
        }

        board[r][c] = 'M';
        planted++; /* 真埋下去才+1 */
    }
#if (0)
    for (int i = 0; i < MINES; i++) /* 重复十次，i只负责次数，循环体里用不到 */
    {
        int r = rand() % ROWS; /* rand（）返回一个很大的随机整数，取余数 */
        int c = rand() % COLS;
        board[r][c] = 'M'; /* 完全没有触碰到print_board ，因为它是读取数组来打印的*/
    }
#endif
} // 快速在行尾添加注释：shift+alt+A//
/* ROWS COLS(数量、尺寸)r c i（位置，下标） */

void print_board(char board[][COLS]) /* 函数要写在main上面 */ /* 知道每行有COLS格，可以计算位置 */
{
    /* 第二趟：把每个格子打出来 */
    /* 列标头：只在最上面打一次 */
    printf("   "); /*三个空格：%2d（两格）+ 空格（一格）*/
    for (int c = 0; c < COLS; c++)
    {
        printf("%2d", c + 1); /* +1是因为下标从0开始，编号从1开始，差1 */
    }
    printf("\n");
    /* 棋盘：9 行，每行一次 */
    for (int r = 0; r < ROWS; r++)
    {
        printf("%2d ", r + 1); /* 行号：2 格数字 + 1 空格 */
        for (int c = 0; c < COLS; c++)
        {
            printf("%2c", board[r][c]); /* 9 个格子 ，显示用c+1，取值用c*/
        }
        printf("\n"); /* 这行打完才换行 */
    }
}

int count_mines(char board[][COLS], int r, int c) /* 给定一格（r，c），返回2周围8格里的雷数 */
{
    int count = 0;

    for (int dr = -1; dr <= 1; dr++)
    {
        for (int dc = -1; dc <= 1; dc++)
        {
            if (dr == 0 && dc == 0) /* 自己不算 */
                continue;

            int nr = r + dr; /* 邻居的行 */
            int nc = c + dc; /* 邻居的列 */

            if (nr < 0 || nr >= ROWS) /* 越界的跳过 */
                continue;
            if (nc < 0 || nc >= COLS)
                continue;

            if (board[nr][nc] == 'M')
                count++;
        }
    }
    return count;
}

void fill_numbers(char board[][COLS])
{
    for (int r = 0; r < ROWS; r++)
    {
        for (int c = 0; c < COLS; c++)
        {
            if (board[r][c] == 'M')
                continue; /* 雷格不用算 */
            int n = count_mines(board, r, c);
            if (n == 0)
            {
                board[r][c] = ' '; /* 周围没雷，显示空白 */
            }
            else
            {                          /* '0'的码值是48，‘1’是49，依次递增 */
                board[r][c] = '0' + n; /* 数字转成字符才能打印*/
            }
        }
    }
}

void init_show(char show[][COLS])
{
    for (int r = 0; r < ROWS; r++)
    {
        for (int c = 0; c < COLS; c++)
        {
            show[r][c] = '*';
        }
    }
}
/* 数一数玩家盘上还剩几个未翻开的格子 */
int count_hidden(char show[][COLS])
{
    int n = 0;

    for (int r = 0; r < ROWS; r++)
    {
        for (int c = 0; c < COLS; c++)
        {
            if (show[r][c] == '*')
                n++; /* 判断条件从是不是'雷'，变成是不是'*' */
        }
    }

    return n;
}

void expand(char board[][COLS], char show[][COLS], int r, int c) /* 函数里头声明的是形参 */
{
    /* 越界，什么都不做 */
    if (r < 0 || r >= ROWS || c < 0 || c >= COLS)
        return;
    show[r][c] = board[r][c];
    /* 只有空白格才继续向外扩散 */
    if (board[r][c] != ' ')
        return;
    /* 八个方向各调一次 */
    for (int dr = -1; dr <= 1; dr++)
    {
        for (int dc = -1; dc <= 1; dc++)
        {
            if (dr == 0 && dc == 0)
                continue;
            expand(board, show, r + dr, c + dc); /* 括号里是调用时传入的值称为实参 */
        }
    }
}

int main(void)
{
    char again;

    srand(time(NULL)); /* 用当前秒数重新设置种子，每次运行产生的雷位置都不一样 */

    do
    {
        char board[ROWS][COLS]; /* 答案盘 */
        char show[ROWS][COLS];  /* 玩家盘 */

        init_board(board);   /* 把这个数组交给函数处理 */
        fill_numbers(board); /* 算数写回棋盘 */

        init_show(show);

        while (1) /* 无限循环 */
        {
            /* 每轮循环：先画，再问，再改 */
            print_board(show); /* 放开头，下一轮自动显示最新盘面 */

            int r, c;                          /* 准备两个整数变量 */
            printf("输入行 列(1-%d): ", ROWS); /* 输入行 列（1-9） */
            scanf("%d %d", &r, &c);            /* scanf要把读到的值写进变量，所以传地址（&r）。少了&程序会崩溃。 */
                                               /* '\n'还留在缓冲区 */
            /* 检查输入是否在棋盘内 */
            if (r < 1 || r > ROWS || c < 1 || c > COLS) /* 玩家看到的行号，合理范围为1-9 */
            {
                printf("坐标超出范围，重新输入\n");
                continue;
            }
            r--;
            c--; /* 数组下标，合理范围为0-8 */

            /* 踩雷判定 */
            if (board[r][c] == 'M')
            {
                printf("踩雷了！游戏结束\n");
                break;
            }

#if (0)
            show[r][c] = board[r][c]; /* 翻开 */
#endif
            expand(board, show, r, c);
            if (count_hidden(show) == MINES)
            { /* 只剩雷了 */
                print_board(board);
                printf("胜利！全部清空\n");
                printf("剩余未翻开：%d\n", count_hidden(show));
            }
        }

        printf("\n再来一局?(y/n): ");
        scanf(" %c", &again); /* 空格：吃掉上一次输入残留的回车 */
    } while (again == 'y');

#if (0)
    show[r - 1][c - 1] = board[r - 1][c - 1]; /* 翻开这一格 ，一次格对格的复制*/
    print_board(show);                        /* 再打印同一个数组 */
/* 数组没有被复制，函数修改的就是原数组，函数返回类型用void就行 */
#endif
    return 0;
}
/* srand只调一次，放在main开头。不要放进循环，否则每次重置种子，反而会出现重复位置 */

#if (0)
int main(void)
{
    int n = 5; /* 一共打几行 */

    for (int r = 1; r <= n; r++)
    {                                   /* 第 r 行 */
        for (int s = 0; s < n - r; s++) /* 先打空格，把星号推到中间 */
            printf(" ");
        for (int k = 0; k < 2 * r - 1; k++) /* 再打星号，奇数个 */
            printf("*");
        printf("\n"); /* 一行结束换行 */
    }
    return 0;
}
#endif