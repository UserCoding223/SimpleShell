#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/wait.h>
#include <sys/types.h>
#include <unistd.h>
#include <signal.h>
#include <fcntl.h>

void ciclo_shell(void);
char* leer_linea(void);
char **tokenizar(char *arg);
int ejecucion(char** tokens);
int lanzar(char** tokens);
int shell_cd(char** tokens);
int shell_exit(char** tokens);
int shell_help(char** tokens);
void imprimir_prompt(void);
void redireccionar(char** tokens);

int main(void) {
    signal(SIGINT, SIG_IGN);
    ciclo_shell();
    return EXIT_SUCCESS;
}

void ciclo_shell(void)
{
    char *linea;
    char **argumentos;
    int status = 1;
    

    do
    {
        imprimir_prompt();
        linea = leer_linea();
        argumentos = tokenizar(linea);
        status = ejecucion(argumentos);
        free(linea);
        free(argumentos);
    } while (status);
}

char* leer_linea(void)
{
    int posicion = 0;
    int buffer_size = 1024;
    char *buffer = malloc(buffer_size * sizeof(char));
    if (buffer == NULL)
    {
        fprintf(stderr, "Error allocating memory\n");
        exit(EXIT_FAILURE);
    }
    int c;

    do
    {
        c = getchar();
        if (c == EOF && posicion == 0)
        {
            free(buffer);
            printf("\n");
            exit(EXIT_SUCCESS);
        }
        if (c == EOF || c == '\n')
        {
            buffer[posicion] = '\0';
            return buffer;
        }
        buffer[posicion] = c;
        posicion++;
        if (posicion >= buffer_size)
        {
            buffer_size *= 2;
            buffer = realloc(buffer, sizeof(char) * buffer_size);
            if (!buffer)
            {
                fprintf(stderr, "Error allocating memory\n");
                exit(EXIT_FAILURE);
            }
        }

    } while (1);
}

char** tokenizar(char* arg)
{
    int posicion = 0;
    int buffer_size = 64;
    char** tokens = malloc(sizeof(char*) * buffer_size);
    if(!tokens)
    {
        fprintf(stderr, "Error allocating memory\n");
        exit(EXIT_FAILURE);
    }
    char* linea = arg;

    tokens[posicion] = strtok(linea, " \t\r\n\a");
    while(tokens[posicion] != NULL)
    {
        posicion++;
        if (posicion >= buffer_size)
        {
            buffer_size *= 2;
            tokens = realloc(tokens, sizeof(char*) * buffer_size);
            if (!tokens)
            {
                fprintf(stderr, "Error allocating memory\n");
                exit(EXIT_FAILURE);
            }
        }
        tokens[posicion] = strtok(NULL, " \t\r\n\a");
    }
    return tokens;
}

int ejecucion(char** tokens)
{
    if (tokens[0] == NULL)
    {
        return 1;
    }
    if(strcmp(tokens[0], "cd") == 0)
    {
        return shell_cd(tokens);
    }
    else if(strcmp(tokens[0], "exit") == 0)
    {
        return shell_exit(tokens);
    }
    else if(strcmp(tokens[0], "help") == 0)
    {
        return shell_help(tokens);
    }
    return lanzar(tokens);
}

int lanzar(char** tokens)
{
    pid_t program = fork();
    if (program < 0)
    {
        fprintf(stderr, "There was an error\n");
        return 1;
    }

    else if (program == 0)
    {
        signal(SIGINT, SIG_DFL);
        redireccionar(tokens);
        int status_code = execvp(tokens[0], tokens);

        if (status_code == -1)
        {
            perror("shell");
            exit(EXIT_FAILURE);
        }
    }

    else if (program > 0)
    {
        int estado;
        pid_t child_pid = waitpid(program, &estado, 0);
        if (child_pid < 0)
        {
            fprintf(stderr, "There was an error\n");
            exit(EXIT_FAILURE);
        }
    }
    return 1;
}

int shell_cd(char** tokens)
{
    char* palabra;
    if (tokens[1] == NULL)
    {
        palabra = getenv("HOME");
        if(palabra == NULL)
        {
            fprintf(stderr, "There was an error finding HOME\n");
        }
        else
        {
            if (chdir(palabra) != 0)
            {
                perror("Shell");
            }
        }
        
    }
    else if (chdir(tokens[1]) != 0)
    {
        perror("Shell");
    }
    return 1;
}

int shell_exit(char** tokens)
{
    return 0;
}

int shell_help(char** tokens)
{
    printf("Shell created by: Ivan\n");
    printf("This is a SimpleShell that can run system programs.");
    printf("I also made some internal commands like cd, exit, help, redirection and ~\n");
    return 1;
}

void imprimir_prompt(void)
{
    char* palabra;
    char ruta[1024];
    long longitud;

    if (getcwd(ruta, sizeof(ruta)) == NULL)
    {
        printf("> ");
    }
    else
    {
        palabra = getenv("HOME");
        longitud = strlen(palabra);
        if (strncmp(ruta, palabra, longitud) == 0)
        {
            printf("~%s>", &ruta[longitud]);
        }
        else
        {
            printf("%s", ruta);
        }
    }
}

void redireccionar(char** tokens)
{
    for(int i = 0; tokens[i] != NULL; i++)
    {
        if (strcmp(tokens[i], ">>") == 0)
        {
            tokens[i] = NULL;
            if (tokens[i + 1] == NULL)
            {
                perror("Shell");
                exit(EXIT_FAILURE);
            }
            else
            {
                i++;
            }
            int archivo = open(tokens[i], O_WRONLY | O_CREAT | O_APPEND, 0644);
            if(archivo == -1)
            {
                perror("Shell");
            }
            dup2(archivo, 1);
            close(archivo);
        }
        if (strcmp(tokens[i], ">") == 0)
        {
            tokens[i] = NULL;
            if (tokens[i + 1] == NULL)
            {
                perror("Shell");
                exit(EXIT_FAILURE);
            }
            else
            {
                i++;
            }
            int archivo = open(tokens[i], O_WRONLY | O_CREAT | O_TRUNC, 0644);
            if(archivo == -1)
            {
                fprintf(stderr, "There was an error creating the file\n");
            }
            dup2(archivo, 1);
            close(archivo);
        }
        if (strcmp(tokens[i], "<") == 0)
        {
            tokens[i] = NULL;
            if(tokens[i + 1] == NULL)
            {
                perror("Shell");
                exit(EXIT_FAILURE);
            }
            else
            {
                i++;
            }
            int archivo = open(tokens[i], O_RDONLY);
            if (archivo == -1)
            {
                fprintf(stderr, "There was an error creating the file\n");
            }
            dup2(archivo, 0);
            close(archivo);
        }
    }
    return;
}