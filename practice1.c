#include <stdio.h>
#define SIZE 9
/* ctrl+\:直接把当前编辑器拆开成左右两栏 */
void init_board(char board[SIZE][SIZE])
{
    for (int r = 0; r < SIZE; r++)
    {
        for (int c = 0; c < SIZE; c++)
        {
            board[r][c] = '.'; /* 错误写法：board[SIZE][SIZE] */
        }
    }
}

void print_board(char board[SIZE][SIZE])
{ /* 打印列标头 */
    printf("   ");
    for (int c = 0; c < SIZE; c++)
    {
        printf("%2d", c + 1);
    }
    printf("\n");

    for (int r = 0; r < SIZE; r++)
    {

        printf("%2d ", r + 1);
        for (int c = 0; c < SIZE; c++)
        {
            printf("%2c", board[r][c]);
        }

        printf("\n");
    }
} /* 数组声明不能省第一维，数组参数可以，数组下标访问必须是变量 */

int check_win(char board[][SIZE], int r, int c, char who) /* 所有执行路径都必须给一个返回值 */
{
    int dr[4] = {0, 1, 1, 1};  /* 四个方向上的行偏移 */
    int dc[4] = {1, 0, 1, -1}; /* 四个方向上的列偏移 */

    for (int d = 0; d < 4; d++)
    {
        int count = 1; /* 自己算一个 */
        /* 正方向 */
        for (int k = 1; k <= 4; k++) /*dr[d]:每走一格变多少 k：走几步 */
        {
            int nr = r + dr[d] * k;
            int nc = c + dc[d] * k;
            if (nr < 0 || nr >= SIZE || nc < 0 || nc >= SIZE)
                break;
            if (board[nr][nc] != who)
                break;
            count++;
        }

        for (int k = 1; k <= 4; k++)
        {
            int nr = r - dr[d] * k;
            int nc = c - dc[d] * k;
            if (nr < 0 || nr >= SIZE || nc < 0 || nc >= SIZE)
                break;
            if (board[nr][nc] != who)
                break;
            count++;
        }

        if (count >= 5)
            return 1; /* 非0就是真，赢了 */
    }
    return 0;
}

int main(void)
{
    char board[SIZE][SIZE];
    char turn = 'X';
    init_board(board);

    while (1)
    {
        print_board(board);

        int r, c;
        printf("%c 落子，输入行 列（1-%d)", turn, SIZE);
        scanf("%d %d", &r, &c);

        if (r < 1 || r > SIZE || c < 1 || c > SIZE)
        {
            printf("坐标超出范围，重新输入\n");
            continue;
        }
        r--;
        c--;
        if (board[r][c] != '.')
        {
            printf("这格已经有棋子，重新输入\n");
            continue;
        }
        board[r][c] = turn;

        if (check_win(board, r, c, turn))
        { /* board:去这张棋盘上查 r,c：查刚落下的这颗棋子 turn：查自己这方的棋子 */
            print_board(board);
            printf("%c 获胜！\n", turn);
            break;
        }

        if (turn == 'X')
        {
            turn = '0';
        }
        else
        {
            turn = 'X';
        }
    }

    return 0;
}
/*  有类型 → 声明；在函数头 → 参数；只有变量名 → 访问
数组声明[]里面通常是常量或宏，数组参数第一维空/常量，第二维常量
*/