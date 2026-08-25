#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define FILE_NAME "file.txt"
#define KEY "CyberTalent2026"

typedef struct {
    unsigned char S[256];
    int i;
    int j;
} RC4_CTX;

void rc4_init(RC4_CTX *ctx, const unsigned char *key, size_t key_len)
{
    int i;
    int j = 0;
    unsigned char temp;

    for (i = 0; i < 256; i++) {
        ctx->S[i] = (unsigned char)i;
    }

    for (i = 0; i < 256; i++) {
        j = (j + ctx->S[i] + key[i % key_len]) & 0xFF;

        temp = ctx->S[i];
        ctx->S[i] = ctx->S[j];
        ctx->S[j] = temp;
    }

    ctx->i = 0;
    ctx->j = 0;
}

void rc4_crypt(RC4_CTX *ctx, unsigned char *data, size_t len)
{
    size_t n;
    unsigned char temp;
    unsigned char k;

    for (n = 0; n < len; n++) {
        ctx->i = (ctx->i + 1) & 0xFF;
        ctx->j = (ctx->j + ctx->S[ctx->i]) & 0xFF;

        temp = ctx->S[ctx->i];
        ctx->S[ctx->i] = ctx->S[ctx->j];
        ctx->S[ctx->j] = temp;

        k = ctx->S[(ctx->S[ctx->i] + ctx->S[ctx->j]) & 0xFF];

        data[n] ^= k;
    }
}

int main(void)
{
    FILE *file;
    unsigned char *buffer;
    long file_size;
    size_t bytes_read;

    const unsigned char key[] = KEY;
    size_t key_len = strlen(KEY);

    RC4_CTX ctx;

    file = fopen(FILE_NAME, "rb");

    if (file == NULL) {
        perror("Error opening encrypted file");
        return 1;
    }

    fseek(file, 0, SEEK_END);
    file_size = ftell(file);
    rewind(file);

    if (file_size < 0) {
        printf("Unable to determine file size.\n");
        fclose(file);
        return 1;
    }

    buffer = malloc((size_t)file_size);

    if (buffer == NULL && file_size > 0) {
        printf("Memory allocation failed.\n");
        fclose(file);
        return 1;
    }

    bytes_read = fread(buffer, 1, (size_t)file_size, file);
    fclose(file);

    if (bytes_read != (size_t)file_size) {
        printf("Error reading encrypted file.\n");
        free(buffer);
        return 1;
    }

    rc4_init(&ctx, key, key_len);

    rc4_crypt(&ctx, buffer, bytes_read);

    file = fopen(FILE_NAME, "wb");

    if (file == NULL) {
        perror("Error opening file for writing");
        free(buffer);
        return 1;
    }

    if (fwrite(buffer, 1, bytes_read, file) != bytes_read) {
        printf("Error writing decrypted data.\n");
        fclose(file);
        free(buffer);
        return 1;
    }

    fclose(file);
    free(buffer);

    printf("Decryption completed successfully.\n");

    return 0;
}
