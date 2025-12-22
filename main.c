/*
Name: Angelo J Akkara
Batch:25005B
Class:25005B_160
Date: 20/7/2025
Project: Steganography
*/
#include<stdio.h>
#include"encode.h"
#include"types.h"
#include"decode.h"

/*Check operation type*/
OperationType check_operation_type(char *argv[])
{
    switch(argv[1][1])
    {
    case 'e':return e_encode;
        break;
    case 'd':return e_decode;  
         break; 
    default: return e_unsupported;
        break;
    }
}
int main(int argc,char *argv[])                 //argc is no. of strings in command line
{                                               //argv[] contains all the strings in the order
    printf("Your choice -> %c\n",argv[1][1]);
    if(check_operation_type(argv)==e_encode)
    {
        printf("Encoding operation\n");
        EncodeInfo encInfo;
        if(read_and_validate_encode_args(argv,&encInfo)==e_success)
            do_encoding(&encInfo);
        else
            printf("Read and validate not completed\n");
    }
    else if(check_operation_type(argv)==e_decode)
    {
        printf("Decoding operation\n");
        DecodeInfo decInfo;
        if(read_and_validate_decode_args(argv,&decInfo)==e_success)
            do_decoding(&decInfo);
        else
            printf("Read and validate not completed\n");
    }
    else if(check_operation_type(argv)==e_unsupported)
    {
        printf("Invalid Operation");
    }
}