#ifndef ENCODE_H                //Macro for defining the header file
#define ENCODE_H

#include "types.h" // Contains user defined types

/* 
 * Structure to store information required for
 * encoding secret file to source Image
 * Info about output and intermediate data is
 * also stored
 */

#define MAX_SECRET_BUF_SIZE 1
#define MAX_IMAGE_BUF_SIZE (MAX_SECRET_BUF_SIZE * 8)
#define MAX_FILE_SUFFIX 4

typedef struct _EncodeInfo
{
    /* Source Image info */
    char *src_image_fname;                      //Contains name of source image (beautiful.bmp)
    FILE *fptr_src_image;                       //File pointer for source image
    uint image_capacity;                        //Contains image capacity
    uint bits_per_pixel;
    char image_data[MAX_IMAGE_BUF_SIZE];

    /* Secret File Info */
    char *secret_fname;                         //Contains name of secret text file (secret.txt)
    FILE *fptr_secret;                          //File pointer for secret text file
    char extn_secret_file[MAX_FILE_SUFFIX];     //Contains '.txt'
    char secret_data[MAX_SECRET_BUF_SIZE];
    long size_secret_file;                      //Contains number of characters in secret file
    int extn_size;                              //Contains the extension's size (4 if '.txt')

    /* Stego Image Info */
    char *stego_image_fname;                    //Contains name of output image (Default: stego.bmp)
    FILE *fptr_stego_image;                     //File pointer for output image

} EncodeInfo;


/* Encoding function prototype */

/* Check operation type */
OperationType check_operation_type(char *argv[]);

/* Read and validate Encode args from argv */
Status read_and_validate_encode_args(char *argv[], EncodeInfo *encInfo);

/* Perform the encoding */
Status do_encoding(EncodeInfo *encInfo);

/* Get File pointers for i/p and o/p files */
Status open_files(EncodeInfo *encInfo);

/* check capacity */
Status check_capacity(EncodeInfo *encInfo);

/* Get image size */
uint get_image_size_for_bmp(FILE *fptr_image);

/* Get file size */
uint get_file_size(FILE *fptr);

/* Copy bmp image header */
Status copy_bmp_header(FILE *fptr_src_image, FILE *fptr_dest_image);                //1. For copying bmp header file

/* Store Magic String */
Status encode_magic_string(const char *magic_string, EncodeInfo *encInfo);          //2. For encoding magic string

/* Encode secret file extension's size */
Status encode_secret_file_extn_size(int size, EncodeInfo *encInfo);                 //3. For encoding secret file extension's size (Integer 4 if '.txt')

/* Encode secret file extension */
Status encode_secret_file_extn(const char *file_extn, EncodeInfo *encInfo);         //4. For encoding secret file's extension (.txt)

/* Encode secret file size */
Status encode_secret_file_size(long file_size, EncodeInfo *encInfo);                //5. For encoding number of characters in the secret file (Integer value)

/* Encode secret file data*/
Status encode_secret_file_data(EncodeInfo *encInfo);                                //6. For encoding each character in the secret file

/* Encode function, which does the real encoding */
Status encode_data_to_image(char *data, int size, FILE *fptr_src_image, FILE *fptr_stego_image);

/* Encode a byte into LSB of image data array */
Status encode_byte_to_lsb(char data, char *image_buffer);

/* Encode an integer into LSB of image data array */
Status encode_size_to_lsb(int num, char *image_buffer);

/* Copy remaining image bytes from src to stego image after encoding */
Status copy_remaining_img_data(FILE *fptr_src, FILE *fptr_dest);                    //7. For copying the remaining image data from source image to output image

#endif