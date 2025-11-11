#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

typedef uint8_t BYTE;

int main(int argc, char *argv[])
{
    // Verifica se o uso está correto
    if (argc != 2)
    {
        printf("Uso: ./recover arquivo.raw\n");
        return 1;
    }

    // Abre o arquivo de entrada
    FILE *infile = fopen(argv[1], "r");
    if (infile == NULL)
    {
        printf("Não foi possível abrir %s.\n", argv[1]);
        return 1;
    }

    BYTE buffer[512];
    FILE *img = NULL;
    char filename[8];
    int count = 0;

    // Lê o arquivo em blocos de 512 bytes
    while (fread(buffer, 1, 512, infile) == 512)
    {
        // Verifica início de JPEG
        if (buffer[0] == 0xff && buffer[1] == 0xd8 &&
            buffer[2] == 0xff && (buffer[3] & 0xf0) == 0xe0)
        {
            // Se já há uma imagem aberta, fecha
            if (img != NULL)
            {
                fclose(img);
            }

            // Cria novo nome e abre novo arquivo
            sprintf(filename, "%03i.jpg", count);
            img = fopen(filename, "w");
            count++;
        }

        // Se já começou uma imagem, grava nela
        if (img != NULL)
        {
            fwrite(buffer, 1, 512, img);
        }
    }

    // Fecha arquivos abertos
    if (img != NULL)
    {
        fclose(img);
    }
    fclose(infile);

    return 0;
}
