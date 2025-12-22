//#ifndef DECODE
#define DECODE

#include"types.h"

typedef struct DecodeInfo
{
    //Stego Image Info
    char *stego_image_fname;
    FILE *fptr_stego_image;
    char image_buffer[8];

    //Temporary variables
    unsigned char ch;
    //Output File Info
    char *output_filename;
    FILE *fptr_output;
    int ext_size;
    char *extn_secret_file; //if char extn_secret_file[]? wont work
    long size_secret_file;
} DecodeInfo;

//Decoding function prototype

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
Status decode_secret_file(DecodeInfo *decInfo);

//Decode secret file size
Status decode_secret_file_size(DecodeInfo *decInfo);

//Decode secret file Data
Status decode_secret_file_data(DecodeInfo *decInfo);

//Image to data converter
Status image_to_data(char *buff,char *ch);