#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[]) {
    // Verifica se os argumentos são válidos:
    if (argc < 2) { 
        printf("Argumentos inválidos!\n");
        printf("Formato correto: ./problema_N_corpos_sequencial <nome_do_arquivo_de_entrada>\n");
        exit(1);
    }
    
    char *input_name = argv[1];
    FILE *input = fopen(input_name, "r");

    // Verifica se o arquivo de entrada foi aberto corretamente:
    if(input == NULL) {
        printf("O arquivo de entrada %s não foi aberto corretamente!\n", input_name);
        exit(1);
    }

    // Lendo os dados do arquivo de entrada:
    int n, n_steps, dt;

    // Verifica se os parâmetros da simulação são válidos:
    if(fscanf(input, "%d", &n) != 1 || fscanf(input, "%d", &n_steps) != 1 || fscanf(input, "%d", &dt) != 1) {
        printf("Os parâmetros da simulação são inválidos!\n");
        fclose(input);
        exit(1);
    }

    printf("%d\n", n);
    printf("%d\n", n_steps);
    printf("%d\n", dt);

    double *mass = (double*) malloc(n * sizeof(double));
    int *pos_x = (int*) malloc(n * sizeof(int));
    int *pos_y = (int*) malloc(n * sizeof(int));
    double *vel_x = (double*) malloc(n * sizeof(double));
    double *vel_y = (double*) malloc(n * sizeof(double));

    // Verifica se a memória foi alocada corretamente:
    if(mass == NULL || pos_x == NULL || pos_y == NULL || vel_x == NULL || vel_y == NULL) {
        printf("A memória não foi alocada corretamente!\n");
        fclose(input);
        exit(1);
    }

    for(int i = 0; i < n; i++) {
        // Verifica se os parâmetros da simulação são válidos:
        if(fscanf(input, "%lf %d %d %lf %lf", &mass[i], &pos_x[i], &pos_y[i], &vel_x[i], &vel_y[i]) != 5) {
            printf("Os parâmetros da simulação são inválidos!\n");
            fclose(input);
            exit(1);
        }
        printf("%lf %d %d %lf %lf\n", mass[i], pos_x[i], pos_y[i], vel_x[i], vel_y[i]);
    }

    free(mass);
    free(pos_x);
    free(pos_y);
    free(vel_x);
    free(vel_y);

    fclose(input);

    return 0;
}