#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

typedef struct {
    char maq[16];
    char ver[16];
    int n;
    double t, cyc, ins, miss;
} Linha;

Linha v[1000];
int qtd = 0;

void ler_csv(char *nome) {
    FILE *f = fopen(nome, "r");
    char s[256], ok[16];
    int rod;

    if (!f) {
        printf("erro ao abrir %s\n", nome);
        exit(1);
    }

    fgets(s, 256, f); 
    while (fscanf(f, "%15[^,],%15[^,],%d,%d,%lf,%lf,%lf,%lf,%15s\n",
                  v[qtd].maq, v[qtd].ver, &v[qtd].n, &rod,
                  &v[qtd].t, &v[qtd].cyc, &v[qtd].ins, &v[qtd].miss, ok) == 9) {
        if (strcmp(ok, "sim") == 0) { // so conta rodadas com resultado correto
            qtd++;
        }
    }
    fclose(f);
}

void calc(char *maq, char *ver, int n, int col, double *med, double *desv) {
    double x[50], soma = 0, s2 = 0;
    int k = 0;

    for (int i = 0; i < qtd; i++) {
        if (strcmp(v[i].maq, maq) == 0 && strcmp(v[i].ver, ver) == 0 && v[i].n == n) {
            if (col == 0) x[k] = v[i].t;
            else if (col == 1) x[k] = v[i].cyc;
            else if (col == 2) x[k] = v[i].ins;
            else x[k] = v[i].miss;
            soma += x[k];
            k++;
        }
    }

    if (k < 2) { 
        *med = 0;
        *desv = 0;
        return;
    }

    *med = soma / k;
    for (int i = 0; i < k; i++) {
        s2 += (x[i] - *med) * (x[i] - *med);
    }
    *desv = sqrt(s2 / (k - 1));
}

void gerar_grafico(char *arq_out, char *tit, char *ylabel, int col_med, int col_desv) {
    FILE *gp = popen("gnuplot", "w");
    if (!gp) {
        printf("gnuplot nao encontrado\n");
        return;
    }

    char *maqs[] = {"nova", "velha"};
    char *vers[] = {"O0", "O3", "native"};

    fprintf(gp, "set terminal pngcairo size 800,500\n");
    fprintf(gp, "set output '%s'\n", arq_out);
    fprintf(gp, "set title '%s'\n", tit);
    fprintf(gp, "set xlabel 'Tamanho da matriz (n)'\n");
    fprintf(gp, "set ylabel '%s'\n", ylabel);
    fprintf(gp, "set grid\n");
    fprintf(gp, "set key left top\n");
    fprintf(gp, "set datafile separator ','\n");

    fprintf(gp, "plot ");
    int primeiro = 1;
    for (int m = 0; m < 2; m++) {
        for (int b = 0; b < 3; b++) {
            if (!primeiro) fprintf(gp, ", ");
            primeiro = 0;
            int dt = (m == 0) ? 1 : 2; 
            if (col_desv > 0) {
                fprintf(gp, "'< grep \"^%s,%s,\" tabela_medias.csv' using 3:%d:%d with yerrorlines pt 7 dt %d lw 2 title '%s (%s)'",
                        maqs[m], vers[b], col_med, col_desv, dt, maqs[m], vers[b]);
            } else {
                fprintf(gp, "'< grep \"^%s,%s,\" tabela_medias.csv' using 3:%d with linespoints pt 7 dt %d lw 2 title '%s (%s)'",
                        maqs[m], vers[b], col_med, dt, maqs[m], vers[b]);
            }
        }
    }
    fprintf(gp, "\n");
    pclose(gp);
}

int main(int argc, char *argv[]) {
    if (argc < 3) {
        printf("uso: %s resultados_nova.csv resultados_velha.csv\n", argv[0]);
        return 1;
    }

    ler_csv(argv[1]);
    ler_csv(argv[2]);

    FILE *out = fopen("tabela_medias.csv", "w");
    fprintf(out, "maquina,versao,n,tempo_s_media,tempo_s_desvio,cycles_media,cycles_desvio,"
                 "instructions_media,instructions_desvio,cache_misses_media,cache_misses_desvio,ipc\n");

    char *maqs[] = {"nova", "velha"};
    char *vers[] = {"O0", "O3", "native"};

    for (int m = 0; m < 2; m++) {
        for (int b = 0; b < 3; b++) {
            for (int n = 1000; n <= 5000; n += 1000) {
                double tm, td, cm, cd, im, id, mm, md;
                calc(maqs[m], vers[b], n, 0, &tm, &td);
                calc(maqs[m], vers[b], n, 1, &cm, &cd);
                calc(maqs[m], vers[b], n, 2, &im, &id);
                calc(maqs[m], vers[b], n, 3, &mm, &md);
                double ipc = im / cm;

                fprintf(out, "%s,%s,%d,%.6f,%.6f,%.2f,%.2f,%.2f,%.2f,%.2f,%.2f,%.4f\n",
                        maqs[m], vers[b], n, tm, td, cm, cd, im, id, mm, md, ipc);
            }
        }
    }
    fclose(out);

    gerar_grafico("grafico_tempo_s.png", "Tempo de execucao (media de 10 rodadas)", "Tempo (s)", 4, 5);
    gerar_grafico("grafico_cycles.png", "Ciclos de CPU (media de 10 rodadas)", "Ciclos", 6, 7);
    gerar_grafico("grafico_instructions.png", "Instrucoes (media de 10 rodadas)", "Instrucoes", 8, 9);
    gerar_grafico("grafico_cache_misses.png", "Cache misses (media de 10 rodadas)", "Cache misses", 10, 11);
    gerar_grafico("grafico_ipc.png", "IPC medio (10 rodadas)", "IPC (instructions / cycles)", 12, 0);

    printf("pronto: tabela_medias.csv e graficos gerados\n");
    return 0;
}