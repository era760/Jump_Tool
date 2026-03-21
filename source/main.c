#include <stdio.h>
#include <string.h>
#include <unistd.h>

FILE *fp_r;
FILE *fp_w;
int check_name(const char *name, const int noprint)
{
    char line[512];
    // ファイルの先頭から一行ずつ読み込む（fgetsがNULLを返したら終了）
    while (fgets(line, sizeof(line), fp_r) != NULL)
    {
        char existing_name[256];

        // カンマ区切りの場合: 最初のカンマまでを existing_name に入れる
        if (sscanf(line, "%255[^,]", existing_name) == 1)
        {
            // デバッグ用表示
            // printf("Checking: %s against %s\n", existing_name, name);

            if (strcmp(existing_name, name) == 0 && noprint == 0)
            {
                printf("Error: Name '%s' already exists.\n", name);
                return -1;
            }
            else if (strcmp(existing_name, name) == 0 && noprint == 1)
            {
                return -1;
            }
        }
    }
    return 0;
}

int add_target(char *name, char *path)
{
    fp_w = fopen("targets.txt", "a");
    fp_r = fopen("targets.txt", "r");

    if (fp_w == NULL)
    {
        return -1;
    }

    if (check_name(name, 0) == -1)
    {
        // エラーだったら、ここでだけ閉じて終了する
        fclose(fp_w);
        fclose(fp_r);
        return -1;
    }

    char buffer[512];
    snprintf(buffer, sizeof(buffer), "%s,%s\n", name, path);

    printf("buffer: %s\n", buffer);

    fputs(buffer, fp_w);

    fclose(fp_w);
    fclose(fp_r);
    return 0;
}

int main(int argc, char *argv[])
{

    fp_r = fopen("targets.txt", "r");
    if (argc < 2)
    {
        printf("Usage: %s <name>\n", argv[0]);
        return 1;
    }

    if (strcmp(argv[1], "--add") == 0 && argc >= 4)
    {
        // "--add"だった場合（かつ、引数が4つあるか）
        add_target(argv[2], argv[3]);
    }
    // strcmp を使わずに、直接戻り値（数値）をチェックする
    else if (check_name(argv[1], 1) == -1)
    {
        printf("Name '%s' exists.\n", argv[1]);
    }
    else
    {
        printf("Unknown command: %s\n", argv[1]);
        return 1;
    }

    return 0;
}