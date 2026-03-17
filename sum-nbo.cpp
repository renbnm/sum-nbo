#include <stddef.h>
#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <netinet/in.h> 

int main(int argc, char *argv[]) {
	char output[1024] = "", tmp[100];
	uint32_t nbo, hbo, sum = 0;

	if (argc < 2){
                fprintf(stderr, "One or more file input required\n");
		return 1;
	}

	for (int i = 1; i < argc; i++){
		FILE* fp = fopen(argv[i], "rb");
		if (fp == NULL){
			fprintf(stderr, "Failed to open file %s\n", argv[i]);
			return 1;
		}
		size_t r = fread(&nbo, sizeof(uint32_t), 1, fp);
		fclose(fp);
		if (r != 1){
			fprintf(stderr, "Failed to read file %s\n", argv[i]);
			return 1;
		}
		hbo = ntohl(nbo);
		sum += hbo;
		if (i!=1) strcat(output, " + ");
		sprintf(tmp, "%u(0x%08x)", hbo, hbo);
		strcat(output, tmp);
	}
	printf("%s = %u(0x%08x)\n", output, sum, sum);

	return 0;
}
