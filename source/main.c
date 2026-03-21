#include <stdio.h>
#include <string.h>
#include <unistd.h>

#define FILE_PATH "/home/user/workspace/Jump_Tool/source/targets.txt"

// ------------------------------
// 名前チェック & パス取得
// ------------------------------
int check_name(const char *name, int mode)
{
    FILE *fp = fopen(FILE_PATH, "r");
    if (fp == NULL)
        return 0;

    char line[512];

    while (fgets(line, sizeof(line), fp) != NULL)
    {
        char existing_name[256];

        if (sscanf(line, "%255[^,]", existing_name) == 1)
        {
            if (strcmp(existing_name, name) == 0)
            {
                // モード1: パス出力（jコマンド用）
                if (mode == 1)
                {
                    char path[256];
                    if (sscanf(line, "%*[^,],%255s", path) == 1)
                    {
                        printf("%s", path);
                    }
                }

                fclose(fp);
                return 1; // 見つかった
            }
        }
    }

    fclose(fp);
    return 0; // 見つからない
}

// ------------------------------
// 追加処理
// ------------------------------
int add_target(char *name, char *path)
{
    // 重複チェック
    if (check_name(name, 0))
    {
        printf("Error: Name '%s' already exists.\n", name);
        return -1;
    }

    FILE *fp = fopen(FILE_PATH, "a");
    if (fp == NULL)
        return -1;

    fprintf(fp, "%s,%s\n", name, path);

    fclose(fp);

    printf("Added: %s -> %s\n", name, path);
    return 0;
}

// ------------------------------
// メイン
// ------------------------------
int main(int argc, char *argv[])
{
    if (argc < 2)
    {
        printf("Usage:\n");
        printf("  %s --add <name> <path>\n", argv[0]);
        printf("  %s <name>\n", argv[0]);
        return 1;
    }

    // 追加コマンド
    if (strcmp(argv[1], "--add") == 0)
    {
        if (argc < 4)
        {
            printf("Usage: %s --add <name> <path>\n", argv[0]);
            return 1;
        }

        return add_target(argv[2], argv[3]);
    }

    // ジャンプ用（パス出力）
    if (check_name(argv[1], 1))
    {
        return 0;
    }

    printf("Error: '%s' not found.\n", argv[1]);
    return 1;
}