#include <stdio.h>
#include <stdlib.h>
#include <string.h>

long long pega_valor(char *ev) {
    FILE *f = fopen("perf.txt", "r");
    char s[256];
    long long soma = 0;

    if (!f) return 0;

    while (fgets(s, 256, f)) {
        if (s[0] >= '0' && s[0] <= '9' && strstr(s, ev)) {
            soma += atoll(s);
        }
    }

    fclose(f);
    return soma;
}

int main(int argc, char *argv[]) {
    char cmd[512], arq[100];
    FILE *f;
    int ok;

    if (argc < 4) {
        printf("uso: %s maquina versao prog\n", argv[0]);
        return 1;
    }

    sprintf(arq, "resultados_%s.csv", argv[1]);

    f = fopen(arq, "r");
    if (!f) {
        f = fopen(arq, "w");
        fprintf(f, "maquina,versao,n,rodada,tempo_s,cycles,instructions,cache_misses,correto\n");
    }
    fclose(f);

    f = fopen(arq, "a");

    for (int n = 1000; n <= 5000; n += 1000) {
        for (int r = 1; r <= 10; r++) {
            sprintf(cmd,
                    "OMP_NUM_THREADS=4 perf stat -x, -o perf.txt "
                    "-e duration_time,cycles,instructions,cache-misses "
                    "%s 1E-10 0 A%d.bin B%d.bin saida.bin > log.txt",
                    argv[3], n, n);
            system(cmd);

            sprintf(cmd, "./diff-mat.exec 1E-10 X%d.bin saida.bin | grep -qF '[true]'", n);
            ok = system(cmd);

            double t = pega_valor("duration_time") / 1e9;
            long long cyc = pega_valor("cycles");
            long long ins = pega_valor("instructions");
            long long miss = pega_valor("cache-misses");

            fprintf(f, "%s,%s,%d,%d,%.4f,%lld,%lld,%lld,%s\n",
                    argv[1], argv[2], n, r, t, cyc, ins, miss,
                    ok == 0 ? "sim" : "nao");
            fflush(f);

            printf("%s %s n=%d r=%d -> %.4fs (%s)\n",
                   argv[1], argv[2], n, r, t, ok == 0 ? "sim" : "nao");
        }
    }

    fclose(f);
    return 0;
}
