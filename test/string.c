#include <milk/collections/string.h>
#include <stdio.h>

int main(){
    string s = string_new("Привет мир!");
    char* cs = "Привет мирочек!";
    
    printf("Custom string\n");
    printf("%s, len: %d\n", string_raw(&s), s.len_chars);
    printf("default string\n");
    printf("%s, len: %d\n", cs, strlen(cs));

    string_free(&s);
}
