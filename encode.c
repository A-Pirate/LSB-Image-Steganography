#include <stdio.h>
#include <string.h>
#include "encode.h"                                     //Including all the header files required
#include "types.h"
#include "common.h"

/* Function Definitions */

/* Get image size
 * Input: Image file ptr
 * Output: width * height * bytes per pixel (3 in our case)
 * Description: In BMP Image, width is stored in offset 18,
 * and height after that. size is 4 bytes
 */
uint get_image_size_for_bmp(FILE *fptr_image)       //Function for getting image size
{
    uint width, height;
    // Seek to 18th byte
    fseek(fptr_image, 18, SEEK_SET);

    // Read the width (an int)
    fread(&width, sizeof(int), 1, fptr_image);
    printf("width = %u\n", width);

    // Read the height (an int)
    fread(&height, sizeof(int), 1, fptr_image);
    printf("height = %u\n", height);

    rewind(fptr_image);
    // Return image capacity
    return width * height * 3;                  // Multiplying wuth 3 because we are converting it from pixel to byte, one pixel contains RGB.
}

/* 
 * Get File pointers for i/p and o/p files
 * Inputs: Src Image file, Secret file and
 * Stego Image file
 * Output: FILE pointer for above files
 * Return Value: e_success or e_failure, on file errors
 */
Status open_files(EncodeInfo *encInfo)              //Function for opening the files
{
    printf("INFO: Opening required files\n");
    // Src Image file
    encInfo->fptr_src_image = fopen(encInfo->src_image_fname, "r");         //Opening the source image file in read mode
    // Do Error handling
    if (encInfo->fptr_src_image == NULL)
    {
    	perror("fopen");
    	fprintf(stderr, "ERROR: Unable to open file %s\n", encInfo->src_image_fname);

    	return e_failure;
    }
    printf("INFO: Opened %s\n", encInfo->src_image_fname);

    // Secret file
    encInfo->fptr_secret = fopen(encInfo->secret_fname, "r");           //Opening the secret text file in read mode
    // Do Error handling
    if (encInfo->fptr_secret == NULL)
    {
    	perror("fopen");
    	fprintf(stderr, "ERROR: Unable to open file %s\n", encInfo->secret_fname);

    	return e_failure;
    }
    printf("INFO: Opened %s\n", encInfo->secret_fname);

    // Stego Image file
    encInfo->fptr_stego_image = fopen(encInfo->stego_image_fname, "w");     //Opening the output image file in write mode
    // Do Error handling
    if (encInfo->fptr_stego_image == NULL)
    {
    	perror("fopen");
    	fprintf(stderr, "ERROR: Unable to open file %s\n", encInfo->stego_image_fname);

    	return e_failure;
    }
    printf("INFO: Opened %s\n", encInfo->stego_image_fname);

    printf("INFO: Done\n");
    // No failure return e_success
    return e_success;
}

Status read_and_validate_encode_args(char *argv[], EncodeInfo *encInfo)         //Function for validating and reading the arguments for encoding
{

    if(argv[2] == NULL)                                             //Checking if the third argument is present or not
    {
        printf("ERROR: Encoding : ./a.out -e <.bmp file> <.txt file> [output file]\n");
        return e_failure;
    }

    char *extn = strchr(argv[2], '.');                              //If present, checking the '.bmp' extension
    if(extn && strcmp(extn,".bmp") == 0)
        encInfo->src_image_fname = argv[2];                         //If true, storing the name
    else
    {
        printf("ERROR: Encoding : ./a.out -e <.bmp file> <.txt file> [output file]\n");
        return e_failure;
    }

    char * arr[4] = {".txt",".c",".cpp",".sh"};

    int flag = 0;
    char *ptr;

    if(argv[3] == NULL)                                             //Checking if the forth argument is present or not
    {
        printf("ERROR: Encoding : ./a.out -e <.bmp file> <.txt file> [output file]\n");
        return e_failure;
    }

    char *extn1 = strchr(argv[3],'.');                              //If present, checking the '.' in it
    if(extn1 == NULL)                                               //If '.' is not there
    {
        printf("ERROR: Encoding : ./a.out -e <.bmp file> <.txt file> [output file]\n");
        return e_failure;
    }

    for(int i = 0;i < 5;i++)                                        //Checking if the present extension is valid for encoding
    {
        if(strstr(argv[3],arr[i]) != NULL)
        {
            encInfo->secret_fname = argv[3];
            char *ptr = strchr(argv[3],'.');

            int j = 0;
            while(ptr[j])
            {
                encInfo->extn_secret_file[j] = ptr[j];
                j++;
            }

            encInfo->extn_size = j;
            flag++;
            break;
        }        
    }
    if(!flag)                                               //If invalid
    {
        printf("ERROR: Encoding : ./a.out -e <.bmp file> <.txt file> [output file]\n");
        return e_failure;
    }

    if(argv[4] == NULL)                                     //If fifth argument is not there
    {
        printf("INFO: Output file not mentioned. Creating stego.bmp as default.\n");
        encInfo->stego_image_fname = "stego.bmp";           //If its not there, storing the default name 
        return e_success;
    }
    else
    {
        char *extn2 = strchr(argv[4], '.');                 //If present, checking if '.bmp' is present
        if(extn2 && strcmp(extn2,".bmp") == 0)
            encInfo->stego_image_fname = argv[4];           //If its there, storing the name
        else
        {
            printf("ERROR: Encoding : ./a.out -e <.bmp file> <.txt file> [output_file.bmp]\n");
            return e_failure;
        }
    }
    return e_success;

}

//MAIN ENCODING FUNCTION/
Status do_encoding(EncodeInfo *encInfo)
{
                                        //Doing the encoding procedure in the correct order by calling required functions
    open_files(encInfo);
    printf("INFO: ## Encoding Procedure Started ##\n");
    check_capacity(encInfo);

    if(copy_bmp_header(encInfo->fptr_src_image, encInfo->fptr_stego_image) != e_success)
    {
        printf("ERROR: Could not complete copying image header.\n");
        return e_failure;
    }
    if(encode_magic_string(MAGIC_STRING, encInfo) != e_success)
    {
        printf("ERROR: Could not encode magic string signature.\n");
        return e_failure;
    }
    if(encode_secret_file_extn_size(encInfo->extn_size, encInfo) != e_success)
    {
        printf("ERROR: Could not encode %s extension size.\n", encInfo->secret_fname);
        return e_failure;
    }

    if(encode_secret_file_extn(encInfo->extn_secret_file, encInfo) != e_success)
    {
        printf("ERROR: Could not encode %s extension.\n", encInfo->secret_fname);
        return e_failure;
    }

    if(encode_secret_file_size(encInfo->size_secret_file, encInfo) != e_success)
        {
        printf("ERROR: Could not encode %s size.\n", encInfo->secret_fname);
        return e_failure;
    }

    if(encode_secret_file_data(encInfo) != e_success)
        {
        printf("ERROR: Could not encode %s data.\n", encInfo->secret_fname);
        return e_failure;
    }

    if(copy_remaining_img_data(encInfo->fptr_src_image, encInfo->fptr_stego_image) != e_success)
        {
        printf("ERROR: Could not copy remaining image data.\n");
        return e_failure;
    }

    printf("INFO: ## Encoding Done Successfully. ##\n");

}

Status check_capacity(EncodeInfo *encInfo)          //Function for checking capacity
{
    printf("INFO: Checking for %s size\n", encInfo->secret_fname);
    encInfo->size_secret_file = get_file_size(encInfo->fptr_secret);    //Getting the size of the text file

    if(encInfo->size_secret_file != 0)              //If the text file is not empty
        printf("INFO: Done. Not Empty.\n");
    else
    {
        printf("ERROR: %s is empty.\n", encInfo->secret_fname);
        return e_failure;
    }
    
    printf("INFO: Checking for %s capacity to handle %s\n", encInfo->src_image_fname, encInfo->secret_fname);
    encInfo->image_capacity = get_image_size_for_bmp(encInfo->fptr_src_image);      //Getting the size of the image file

    if(encInfo->image_capacity > (54 + (strlen(MAGIC_STRING) * 8) + 32 + (strlen(encInfo->extn_secret_file) * 8) + 32 + (encInfo->size_secret_file * 8)))
    {
        printf("INFO: Done. Found OK.\n");              //If the image file has the capacity to handle the text file
        return e_success;
    }
    else                                                //If it does not the capacity
    {
        printf("ERROR: Not enough capacity to handle %s\n", encInfo->secret_fname);
        return e_failure;
    }
}

uint get_file_size(FILE *fptr)                          //Function for getting the size of text file
{

    fseek(fptr,0,SEEK_END);
    return ftell(fptr);
}

Status copy_bmp_header(FILE *fptr_src_image, FILE *fptr_dest_image)         //Function for copying the bmp header
{
    printf("INFO: Copying Image Header.\n");
    char buffer[54];

    fread(buffer,1,54,fptr_src_image);
    fwrite(buffer,1,54,fptr_dest_image);
    if(ftell(fptr_src_image) == ftell(fptr_dest_image))                     //checking if its successfully copied
    {
        printf("INFO: Done.\n");
        return e_success;
    }
    else
        return e_failure;
}

Status encode_magic_string(const char *magic_string, EncodeInfo *encInfo)   //Function for encoding the magic string
{
    printf("INFO: Encoding Magic String Signature.\n");
    char temp[strlen(magic_string)];
    strcpy(temp, magic_string);
    encode_data_to_image(temp, strlen(temp), encInfo->fptr_src_image, encInfo->fptr_stego_image);
    if(ftell(encInfo->fptr_src_image) == ftell(encInfo->fptr_stego_image))  //If encoded successfully
    {
        printf("INFO: Done.\n");
        return e_success;
    }
    else    
        return e_failure;
}
                                                                            //Function for encoding bytes to the image file
Status encode_data_to_image(char *data, int size, FILE *fptr_src_image, FILE *fptr_stego_image)
{
    char buffer[8];
    for(int i = 0;i < size;i++)
    {
        fread(buffer, 8, 1, fptr_src_image);
        encode_byte_to_lsb(data[i], buffer);
        fwrite(buffer, 8, 1, fptr_stego_image);

    }
}

Status encode_byte_to_lsb(char data, char *image_buffer)        //Function for encoding each byte
{
    for(int i = 0;i < 8;i++)
    {
        image_buffer[i] = image_buffer[i] & ~1;

        image_buffer[i] = image_buffer[i] | (unsigned)(data >> (7-i));
    }
}

Status encode_secret_file_extn_size(int size, EncodeInfo *encInfo)      //Function for encoding the extension size of text file
{ 
    printf("INFO: Encoding %s File Extension Size.\n", encInfo->secret_fname);

    char buffer[32];

    fread(buffer,32,1,encInfo->fptr_src_image);
    encode_size_to_lsb(size, buffer);
    fwrite(buffer,32,1,encInfo->fptr_stego_image);
    if(ftell(encInfo->fptr_src_image) == ftell(encInfo->fptr_stego_image))      //Checking if the function is working properly or not
    {
        printf("INFO: Done.\n");
        return e_success;
    }
    else    
        return e_failure;

}

Status encode_size_to_lsb(int num, char *image_buffer)                  //Function for encoding integer values to image file
{
    for(int i = 0;i < 32;i++)
    {
        image_buffer[i] = image_buffer[i] & ~1;
        image_buffer[i] = image_buffer[i] | (unsigned)(num >> (31-i));
    }
}

Status encode_secret_file_extn(const char *file_extn, EncodeInfo *encInfo)  //Function for encoding the text file extension
{
    printf("INFO: Encoding %s File Extension.\n", encInfo->secret_fname);
    int i = 0;
    char buffer[8];

    while(file_extn[i])
    {
        fread(buffer,8,1,encInfo->fptr_src_image);
        encode_byte_to_lsb(*(file_extn + i),buffer);
        fwrite(buffer,8,1,encInfo->fptr_stego_image);
        i++;
    }

    if(ftell(encInfo->fptr_src_image) == ftell(encInfo->fptr_stego_image))      //Checking if the function is working properly or not
    {
        printf("INFO: Done.\n");
        return e_success;
    }
    else    
        return e_failure;
}

Status encode_secret_file_size(long file_size, EncodeInfo *encInfo)         //Function for encoding the text file size
{
    printf("INFO: Encoding %s File Size.\n", encInfo->secret_fname);

    char buffer[32];

    fread(buffer,32,1,encInfo->fptr_src_image);
    encode_size_to_lsb(file_size, buffer);
    fwrite(buffer,32,1,encInfo->fptr_stego_image);

    if(ftell(encInfo->fptr_src_image) == ftell(encInfo->fptr_stego_image))      //Checking if the function is working properly or not
    {
        printf("INFO: Done.\n");
        return e_success;
    }
    else    
        return e_failure;

}

Status encode_secret_file_data(EncodeInfo *encInfo)                         //Function for encoding the text file data
{
    printf("INFO: Encoding %s File Data.\n", encInfo->secret_fname);
    rewind(encInfo->fptr_secret);
    char ch,buffer[8];

    for(long i = 0;i < encInfo->size_secret_file;i++)
    {
        ch = fgetc(encInfo->fptr_secret);
        fread(buffer,8,1,encInfo->fptr_src_image);
        encode_byte_to_lsb(ch,buffer);
        fwrite(buffer,8,1,encInfo->fptr_stego_image);
    }

    if(ftell(encInfo->fptr_src_image) == ftell(encInfo->fptr_stego_image))      //Checking if the function is working properly or not
    {
        printf("INFO: Done.\n");
        return e_success;
    }
    else    
        return e_failure;
}

Status copy_remaining_img_data(FILE *fptr_src, FILE *fptr_dest)         //Function for copying the remaining data to complete output image file
{
    printf("INFO: Copying Left Over Data.\n");
    char ch;

    while(fread(&ch,1,1,fptr_src) > 0 )
    {
        fwrite(&ch,1,1,fptr_dest);
    }

    if(ftell(fptr_src) == ftell(fptr_dest))         //Checking if the function is working properly or not
    {
        printf("INFO: Done.\n");
        return e_success;
    }
    else    
        return e_failure;
}