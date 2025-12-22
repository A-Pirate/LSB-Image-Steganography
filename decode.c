#include<stdio.h>
#include<string.h>
#include <stdlib.h>
#include "types.h"
#include "decode.h"
#include "common.h"
//Read and validate decode args from argv[]
Status read_and_validate_decode_args(char *argv[],DecodeInfo *decInfo);
//Perform the decoding
Status do_decoding(DecodeInfo *decInfo);
//Get file pointers for I/p and O/p files
Status open_stego_files(DecodeInfo *decInfo);
//Skip bmp image header
Status skip_bmp_header(FILE *fptr_stego_image);
//Decode Magic string
Status decode_magic_string(DecodeInfo *decInfo);
//Read secret file extension size
Status decode_secret_file_extn_size(DecodeInfo *decInfo);
//Read secret file extension
Status decode_secret_file_ext(DecodeInfo *decInfo);
//Decode secret file size
Status decode_secret_file_size(DecodeInfo *decInfo);
//Decode secret file Data
Status decode_secret_file_data(DecodeInfo *decInfo);
//Image to data converter
Status image_to_data(char *buff,char *ch);

Status read_and_validate_decode_args(char *argv[],DecodeInfo *decInfo)
{
    /* Firstly check the .bmp present or not (argv[2])
        ->True
            -> Store the file in src_image_fname variable
        ->False
            -> return e_failure;
    */
    if(strstr(argv[2],".bmp")!=NULL){
    char *dot = strchr(argv[2], '.');         // If present, checking if the file has '.bmp' extension
    if (dot && strcmp(dot, ".bmp") == 0)
        decInfo->stego_image_fname = argv[2];    // If true, storing the name
    else
    {
        printf("ERROR: Decoding : ./a.out -d <.bmp file> [output file]\n");
        return e_failure;
    }
    }
    else
    {
        printf("ERROR: Decoding : ./a.out -d <.bmp file> [output file]\n");
        return e_failure;
    }
    printf("Image name: %s\n",decInfo->stego_image_fname);

    if(argv[3]!=NULL){
        if(strchr(argv[3],'.'))
            {
            char *token;
            token = strtok(argv[3], ".");
            char temp[]=".txt";
            decInfo->output_filename=strcat(token,temp);
            decInfo->extn_secret_file=".txt";
            printf("Output File: %s\nExtention format: %s\n",decInfo->output_filename,decInfo->extn_secret_file);
        }
    }
    else{
        decInfo->output_filename="output.txt";
        decInfo->extn_secret_file=".txt";
        printf("Output File: %s\n Extention format: %s\n",decInfo->output_filename,decInfo->extn_secret_file);
    }
    return e_success;
}
Status open_stego_files(DecodeInfo *decInfo)
{
    printf("INFO: Opening required files\n");
    // Stego Image file
    decInfo->fptr_stego_image = fopen(decInfo->stego_image_fname, "r");
    // Do Error handling
    if (decInfo->fptr_stego_image == NULL)
    {
    	perror("fopen");
    	fprintf(stderr, "ERROR: Unable to open stego file %s\n", decInfo->stego_image_fname);
    	return e_failure;
    }
    else 
    {
        printf("INFO: Opened %s\n",decInfo->stego_image_fname);
    }
    // Secret file decoded
    decInfo->fptr_output = fopen(decInfo->output_filename, "w");
    // Do Error handling
    if (decInfo->fptr_output== NULL)
    {
    	perror("fopen");
    	fprintf(stderr, "ERROR: Unable to open file %s\n", decInfo->output_filename);
    	return e_failure;
    }
    else
    printf("INFO: Opened %s",decInfo->output_filename);
    return e_success;
}
//54+2(magic string itself)+4(size of file exten (int))+4((char).txt)+4(size of secret file)+13(char of secret file)
//54+2+4+4+4+13
Status image_to_data(char *buff,char *ch )
{
    for(int i=0;i<8;i++)
    {
        unsigned int temp=buff[i]&1;
        temp=temp<<(7-i);
        *ch= *ch | temp;
    }
}
Status skip_bmp_header(FILE *fptr_stego_image)
{
    fseek(fptr_stego_image,54,SEEK_SET);
    return e_success;
}
Status decode_magic_string(DecodeInfo *decInfo)
{
    printf("INFO: Decoding Magic String Signature.\n");
    char magic[5];
    char buff[16];
    char mg[3];
    for(int i=0;i<2;i++){
    decInfo->ch=0;
    fread(buff,8,1,decInfo->fptr_stego_image);
    image_to_data(buff,&decInfo->ch);
    mg[i]=decInfo->ch;
    }
    mg[2]='\0';
    printf("INFO: Done.\n");
    printf("Enter the magic string:");
    scanf("%s",magic);
    if(strcmp(magic,mg)==0){
        printf("INFO: Entered Magic String Signature is correct. Continuing Decode.\n");
    return e_success;
    }
    else
     {   printf("ERROR: Entered magic string is INCORRECT. Cannot Continue Decode.\n");
        return e_failure;
     }
}

Status decode_secret_file_extn_size(DecodeInfo *decInfo)
{
    char buff[8];
    decInfo->ch=0;
    decInfo->ext_size=0;
    for(int i=0;i<4;i++)
    {
        fread(buff,8,1,decInfo->fptr_stego_image);
        image_to_data(buff,&decInfo->ch);
    decInfo->ext_size= decInfo->ext_size|decInfo->ch;
    }
    printf("Size of extension: %d\n",decInfo->ext_size);
    return e_success;
}
Status decode_secret_file_ext(DecodeInfo *decInfo)
{
    printf("INFO: Decoding Output File Extension.\n");
    char buff[8];
    int i=0;
    decInfo->extn_secret_file = malloc(decInfo->ext_size + 1);  //extn_secret_file is simply pointer you've allocate memomory for the string
    for(;i<decInfo->ext_size;i++)
    {
        decInfo->ch=0;
        fread(buff,8,1,decInfo->fptr_stego_image);
        image_to_data(buff,&decInfo->ch);
        decInfo->extn_secret_file[i]=decInfo->ch;
    }
    decInfo->extn_secret_file[i]='\0';
    printf("Extension: %s\n",decInfo->extn_secret_file);
    printf("INFO: Done.\n");
    return e_success;
}
Status decode_secret_file_size(DecodeInfo *decInfo)
{
    printf("INFO: Decoding %s File Size.\n", decInfo->output_filename);
    char buff[8];
    decInfo->ch=0;
    for(int i=0;i<4;i++)
    {
        fread(buff,8,1,decInfo->fptr_stego_image);
        image_to_data(buff,&decInfo->ch);
    }
    decInfo->size_secret_file=decInfo->ch;
    printf("Size of secret file: %ld\n",decInfo->size_secret_file);
    printf("INFO: Done.\n");
    return e_success;
}
Status decode_secret_file_data(DecodeInfo *decInfo)
{
    printf("INFO: Decoding %s File Data.\n", decInfo->output_filename);
    char buff[decInfo->size_secret_file];
    long i=0;
    for(;i<decInfo->size_secret_file;i++)
    {
        decInfo->ch=0;
        fread(buff,8,1,decInfo->fptr_stego_image);
        image_to_data(buff,&decInfo->ch);
        //printf("%c",decInfo->ch);
        fwrite(&decInfo->ch,1,1,decInfo->fptr_output);
    }
    printf("INFO: Done.\n");
    return e_success;
}
Status do_decoding(DecodeInfo *decInfo)
{
    printf("INFO: ## Decoding Procedure Started ##\n"); // Doing decode process in the correct order by calling required functions
    open_stego_files(decInfo);
    if (skip_bmp_header(decInfo->fptr_stego_image) != e_success)
    {
        printf("ERROR: Unable to skip bmp header\n");
        return e_failure;
    }

    if (decode_magic_string(decInfo) != e_success)
    {
        return e_failure;
    }

    if (decode_secret_file_extn_size(decInfo) != e_success)
    {
        printf("ERROR: Unable to decode file extension size\n");
        return e_failure;
    }

    if (decode_secret_file_ext(decInfo) != e_success)
    {
        printf("ERROR: Unable to decode file extension\n");
        return e_failure;
    }
    if (decode_secret_file_size(decInfo) != e_success)
    {
        printf("ERROR: Unable to decode file size\n");
        return e_failure;
    }

    if (decode_secret_file_data(decInfo) != e_success)
    {
        printf("ERROR: Unable to decode the secret file\n");
        return e_failure;
    }
    printf("INFO: ## Decoding Done Successfully. ##\n");
}