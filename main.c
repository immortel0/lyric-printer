#include<stdio.h>
#include <sys/types.h>
// #include<string.h>
// #include<stdlib.h>



#if defined(_WIN32)
#include<windows.h>

void this_sleep(int milliSecond){
    Sleep(milliSecond);
}

#elif defined(__linux__)
#include<unistd.h>
void this_sleep(int milliSecond){
    usleep(milliSecond * 1000);
}

#else   
    #error "Unsupported OS"

#endif



//def_colour start
// #define RED "\033[31m"
// #define GREEN "\033[32m"
// #define YELLOW "\033[33m"
// #define GREEN "\033[32m"
// #define RESET "\033[m"
//def_colour end

char* OUTPUT_FILE = "output.rs";

const char* KEYWORDS[] = {
    "fn",
    "pub",
    "struct",
    "impl",
    "let"
};

const char DELIMITERS[] = {' ', ':', '.', '(', ')'};


// void synth(const char* text){
//     size_t pos = 0;

//     char word_buf[100] = "\0";
//     size_t word_pos = 0;

//     while(text[pos] != '\0'){
//         word_buf[word_pos] = text[pos];
//         word_buf[word_pos + 1] = '\0';

//         if(text[])
//         printf("%s\n", word_buf);

//         word_pos++;
//         pos++;
//     }

// }



void scroll(const char* text, const char* FILE_PATH){
    int i = 0;

    while(text[i] != '\0'){
        FILE* out = fopen(FILE_PATH, "a");
        fprintf(out, "%c", text[i]);
        fflush(out);
        fclose(out);

        printf("%c", text[i]);
        fflush(stdout);
        this_sleep(60);
        i++;
    }

}

void readFile(char* FILE_PATH){
    FILE* fp = fopen(FILE_PATH, "r");

    fclose(fopen(OUTPUT_FILE, "w"));

    if(fp == NULL){
        perror("Error");
        return;
    }

    char line[100];

    while(fgets(line, sizeof(line), fp) != NULL){
        scroll(line, OUTPUT_FILE);
        this_sleep(1500);
    }

    fclose(fp);
}


int main(){
    // system("cls");
    readFile("lyrics.rs");
    return 0;
}
