#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define G 1.0

typedef struct {
    double mass;
    double pos_x;
    double pos_y;
    double vel_x;
    double vel_y;
}Body;

void calculate_forces(int n, Body *bodies, double *fx, double *fy) {
    for(int i = 0; i < n; i++) {
        fx[i] = 0.0;
        fy[i] = 0.0;

        for(int j = 0; j < n; j++) {
            // Verifica se os corpos são diferentes:
            if(i != j) {
                double dx = bodies[j].pos_x - bodies[i].pos_x;
                double dy = bodies[j].pos_y - bodies[i].pos_y;
                
                double r = sqrt((dx * dx) + (dy * dy));
                
                // Ignora se o valor de r for 0.0:
                if(r == 0.0) {
                    continue;
                }

                double f = (G * bodies[i].mass * bodies[j].mass) / (r * r);
                fx[i] += f * (dx / r);
                fy[i] += f * (dy / r);
            }
        }
    }
}

void update_velocities(int n, Body *bodies, double *fx, double *fy, double dt) {
    for(int i = 0; i < n; i++) {
        double ax = fx[i] / bodies[i].mass;
        double ay = fy[i] / bodies[i].mass;

        bodies[i].vel_x += ax * dt;
        bodies[i].vel_y += ay * dt;
    }
}

void update_positions(int n, Body *bodies, double dt) {
    for(int i = 0; i < n; i++) {
        bodies[i].pos_x += bodies[i].vel_x * dt;
        bodies[i].pos_y += bodies[i].vel_y * dt;
    }
}

void n_body_problem(int n, int n_steps, double dt, Body *bodies) {
    double *fx = (double*) malloc(n * sizeof(double));
    double *fy = (double*) malloc(n * sizeof(double));

    // Verifica se a memória foi alocada corretamente:
    if(fx == NULL || fy == NULL) {
        printf("A memória não foi alocada corretamente!\n");
        free(fx);
        free(fy);
        exit(1);
    }

    for(int i = 0; i < n_steps; i++) {
        calculate_forces(n, bodies, fx, fy);
        update_velocities(n, bodies, fx, fy, dt);
        update_positions(n, bodies, dt);
    }

    free(fx);
    free(fy);
}

void save_output(FILE *output, int n, int n_steps, double dt, Body *bodies) {
    fprintf(output, "%d\n", n);
    fprintf(output, "%d\n", n_steps);
    fprintf(output, "%lf\n", dt);
    
    for(int i = 0; i < n; i++) {
        fprintf(output, "%lf %lf %lf %lf %lf\n", bodies[i].mass, bodies[i].pos_x, bodies[i].pos_y, bodies[i].vel_x, bodies[i].vel_y);
    }
}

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
    int n, n_steps;
    double dt;

    // Verifica se os parâmetros da simulação são válidos:
    if(fscanf(input, "%d", &n) != 1 || fscanf(input, "%d", &n_steps) != 1 || fscanf(input, "%lf", &dt) != 1) {
        printf("Os parâmetros da simulação são inválidos!\n");
        fclose(input);
        exit(1);
    }

    Body *bodies = (Body*) malloc(n * sizeof(Body));

    // Verifica se a memória foi alocada corretamente:
    if(bodies == NULL) {
        printf("A memória não foi alocada corretamente!\n");
        fclose(input);
        exit(1);
    }

    for(int i = 0; i < n; i++) {
        // Verifica se os parâmetros da simulação são válidos:
        if(fscanf(input, "%lf %lf %lf %lf %lf", &bodies[i].mass, &bodies[i].pos_x, &bodies[i].pos_y, &bodies[i].vel_x, &bodies[i].vel_y) != 5) {
            printf("Os parâmetros da simulação são inválidos!\n");
            free(bodies);
            fclose(input);
            exit(1);
        }
    }

    n_body_problem(n, n_steps, dt, bodies);

    FILE *output = fopen("output.txt", "w");

    // Verifica se o arquivo de saída foi criado corretamente:
    if(output == NULL) {
        printf("Ocorreu um erro ao criar o arquivo de saída!\n");
        free(bodies);
        fclose(input);
        exit(1);
    }

    save_output(output, n, n_steps, dt, bodies);

    free(bodies);

    fclose(input);

    return 0;
}