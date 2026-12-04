//////////////////////////////////////////////////////////////////
//
// Tool1.exe
//
// Version 1.0
//
// By : Steve.
//
// For : Drone's Organic Software Project
//
// Date 31 July 2000
//
// This code is all public domain - use it in what you want
// for free, as long as its not criminal.
// You use it at your own risk - I accept no liability
// for any damage caused by this code, accidentally, or otherwise.
//
//////////////////////////////////////////////////////////////////

#include <stdlib.h>

#include "Options.h"
#include "pcxfile.h"
#include "palette.h"
#include "Image32.h"
#include "Image8.h"
#include "ImageUtils.h"
#include "Log.h"
#include "Error.h"

enum {	OUTPUT_GFXPLUSINIS = 0,	// the way Drone needs it.
		OUTPUT_GFXALLINFO		// the way Steve needs it.
		};

Image8  finalimage;
Image32 inputimage;
int final_width  = 0;
int final_height = 0;


int num_imagefiles = 0;
int outputstyle = OUTPUT_GFXPLUSINIS;

int dst_x = 0;
int dst_y = 0;
int dst_h = 0;
int imagesdone = 0;

#define CHARBUF 512

char imagefileout[CHARBUF];
char * optionout = NULL;
char * paletteout = NULL;

// wbp's options to change the default behavior
const absoluteOriginsDefault = false;
const prependGroupNameDefault = true;
const outputAbsoluteOriginsDefault = false;
const outputBase0Default = false;
const pluralGlobalDefault = true;
char fileStringDefault[] = "name";
bool absoluteOrigins;
bool prependGroupName;
bool outputAbsoluteOrigins;
bool outputBase0;
bool pluralGlobal;
char *globalsString;
char *fileString;

// Wrappers for Options Class. The fact we need them suggests we may have
// a problem somewhere in the options spec - never mind now, in we go.  :-)

bool GetOption(char * file, char * section, char * var, int & value, int defaultValue = 0)
{
if((!file) || (!section) || (!var))
	return(0);

char optname[CHARBUF];
ZeroMemory(optname, CHARBUF * sizeof(char));

sprintf(optname, "%s/%s/%s", file, section, var);

Options::Get(optname, value, defaultValue);

return(1);
}

bool GetOption(char * file, char * section, char * var, char *&value, char * defaultValue = NULL)
{
if((!file) || (!section) || (!var))
	return(0);

char optname[CHARBUF];
ZeroMemory(optname, CHARBUF * sizeof(char));

sprintf(optname, "%s/%s/%s", file, section, var);

Options::Get(optname, value, defaultValue);

return(1);
}


bool SetOption(char * file, char * section, char * var, char *&value)
{
if((!file) || (!section) || (!var))
	return(0);

char optname[CHARBUF];
ZeroMemory(optname, CHARBUF * sizeof(char));

sprintf(optname, "%s/%s/%s", file, section, var);

Options::Set(optname, value);

return(1);
}

bool SetOption(char * file, char * section, char * var, int &value)
{
if((!file) || (!section) || (!var))
	return(0);

char optname[CHARBUF];
ZeroMemory(optname, CHARBUF * sizeof(char));

sprintf(optname, "%s/%s/%s", file, section, var);

Options::Set(optname, value);

return(1);
}



//////////////////////////////////////////////////////////////////////////////
// Help File Printer
//////////////////////////////////////////////////////////////////////////////

char helpfilename[] = "Tool.txt";

bool PrintHelpFile()
{
FILE * fp;

fp = fopen(helpfilename, "wt");

if(!fp)
	return(0);

fprintf(fp,"Welcome to tool1 help instructions\n", helpfilename);
fprintf(fp,"\n");
fprintf(fp,"This program does not use command switches.\n");
fprintf(fp,"Instead input parameters are given in a .ini file called options.ini.\n");
fprintf(fp,"which must be situated in a directory called data immediately below\n");
fprintf(fp,"this executables location.\n");
fprintf(fp,"(better systems of switches will be available in later versions hopefully).\n");
fprintf(fp,"\n");
fprintf(fp,"The options.ini file must be constructed as shown in the example below..\n");
fprintf(fp,"\n");
fprintf(fp,"[input]\n");
fprintf(fp,"fileCount = 2\n");
fprintf(fp,"file1 = \"myfile\"\n");
fprintf(fp,"file2 = \"myotherfile\"\n");
fprintf(fp,"\n");
fprintf(fp,"[output]\n");
fprintf(fp,"palette = \"mypal.pcx\"\n");
fprintf(fp,"width  = 480\n");
fprintf(fp,"height = 480\n");
fprintf(fp,"file = \"final\"\n");
fprintf(fp,"style = 0\n");
fprintf(fp,"\n");
fprintf(fp,"The fileCount variable is simply the number of grapics files you wish to compile.\n");
fprintf(fp,"Each one will need its own .ini file (see below).\n");
fprintf(fp,"\n");
fprintf(fp,"file1, file2, etc are the names of each individual file, minus extensions.\n");
fprintf(fp,"Each of the names must match the graphics and .ini filenames being used as input.\n");
fprintf(fp,"\n");
fprintf(fp,"The palette variable is the full name of the pcx file being used to supply the\n");
fprintf(fp,"palette to which all the other images will be matched.\n");
fprintf(fp,"The width and height variables specify the size of the final image.\n");
fprintf(fp,"The file variable indicates the name of the final image (and .ini file) minus\n");
fprintf(fp," extension that you want the program to create.\n");
fprintf(fp,"\n");
fprintf(fp,"The style is an optional variable.\n");
fprintf(fp,"\n");
fprintf(fp,"Set to 1, the program produces a single.pcx file which has sprites individually\n");
fprintf(fp,"bounded by boxes of colour index 255, with sprite origin markers of colour 254. \n");
fprintf(fp,"The background colour is index 0, which is the colour that should be used for\n");
fprintf(fp,"any transparent colour key pixels in the sprites themselves.\n");
fprintf(fp,"No accompanying .ini file is created or needed for this style.\n");
fprintf(fp,"\n");
fprintf(fp,"Set to 0, the program output comprises a compacted .pcx file of all the images fed to the program.\n");
fprintf(fp,"Individual sprites are described in an accompanying .ini file generated by the program\n");
fprintf(fp,"in which coordinates of each sprite in the compacted pcx file are detailed.\n");
fprintf(fp,"This is the default setting\n");
fprintf(fp,"\n");
fprintf(fp,"Each pcx file used as input can have an optional .ini file (ie, myfile.ini)\n");
fprintf(fp,"to show individual sprite location as shown below.\n");
fprintf(fp,"\n");
fprintf(fp,"[global]\n");
fprintf(fp,"spriteCount = 2\n");
fprintf(fp,"name1 = \"mummy\"\n");
fprintf(fp,"name2 = \"daddy\"\n");
fprintf(fp,"\n");
fprintf(fp,"[mummy]\n");
fprintf(fp,"x0 = 0\n");
fprintf(fp,"y0 = 10\n");
fprintf(fp,"x1 = 66\n");
fprintf(fp,"y1 = 50\n");
fprintf(fp,"xO = 20\n");
fprintf(fp,"yO = 5\n");
fprintf(fp,"\n");
fprintf(fp,"[daddy]\n");
fprintf(fp,"x0 = 67\n");
fprintf(fp,"y0 = 10\n");
fprintf(fp,"x1 = 140\n");
fprintf(fp,"y1 = 50\n");
fprintf(fp,"\n");
fprintf(fp,"The spriteCount variable shows the number of subsequent sprites described\n");
fprintf(fp,"The name1, name2, etc variables show the name of each sprite section following.\n");
fprintf(fp,"\n");
fprintf(fp,"The x0, y0 variables show the top left coordinates of the sprite on the source graphic file.\n");
fprintf(fp,"The x1, y1 variables show the bottom right corner.\n");
fprintf(fp,"The xO, yO variables are optional, and show the origin of the sprite in relation to\n");
fprintf(fp,"the sprite's top left corner. The origin should be withing the sprite rectangle itself.\n");
fprintf(fp,"The default origin coordinates are 0,0.\n");
fprintf(fp,"\n");
fprintf(fp,"If no .ini file is supplied for a graphic file, the whole file will be used as a single\n");
fprintf(fp,"sprite and added to the final graphic accordingly. This will allow the output from\n");
fprintf(fp,"animation packages to be used as a source of input for this program.\n");
fprintf(fp,"\n");
fprintf(fp,"Have fun, & see you in the next version.\n");
fprintf(fp,"\n");
fprintf(fp,"Steve 31 July 2000\n");
fprintf(fp,"\n");

printf("Tool1 v 1.0\nBy Steve\nFor Drones Organic Games Project\nThis program is public domain\nInstructions written to file tool.txt\n");

fclose(fp);
return(1);
}



//////////////////////////////////////////////////////////////////////////////
// Private Tool Functions
//////////////////////////////////////////////////////////////////////////////

// Set up the basic parameters for the program from options file here

bool SetOptions(int argc, char *argv[])
{
bool status = 0;

// load options.ini

Options::Load("options");

// Set globals from options parameters

// sprite files

Options::Get("options/input/fileCount", num_imagefiles, 0);
Options::Get("options/output/width" , final_width , 640);
Options::Get("options/output/height", final_height, 480);
Options::Get("options/output/style" , outputstyle, 0);

int value;
Options::Get("options/output/absoluteOrigins", value, outputAbsoluteOriginsDefault ? 1 : 0);
outputAbsoluteOrigins = (value != 0);
Options::Get("options/output/base0", value, outputBase0Default ? 1 : 0);
outputBase0 = (value != 0);
Options::Get("options/output/pluralGlobal", value, pluralGlobalDefault ? 1 : 0);
pluralGlobal = (value != 0);
globalsString = pluralGlobal ? "globals" : "global";
Options::Get("options/output/fileString", fileString, fileStringDefault);

if((outputstyle <  OUTPUT_GFXPLUSINIS) || (outputstyle > OUTPUT_GFXALLINFO))
	outputstyle = OUTPUT_GFXPLUSINIS;

// output graphic & options files

status = finalimage.Set(final_width, final_height);

ZeroMemory(imagefileout , sizeof(char) * CHARBUF);

Options::Get("options/output/file", optionout, "out");

sprintf(imagefileout, "data\\%s.pcx", optionout);

// if we are making a single graphic with no ini file as output,
// we need to close off colours 254 & 255 to allow them to be used
// for sprite boxes and origin markers. These 2 colours may not form
// part of the image in the sprite.
// Will also need to put markers in the image & move the start index
// down the image by raising dst_y a little.

if(outputstyle == OUTPUT_GFXALLINFO)
	{
	finalimage.pal.hi_col = 253;

	finalimage.DrawPixel(0, 0, 0);		// transparent marker
	finalimage.DrawPixel(1, 0, 255);	// sprite box
	finalimage.DrawPixel(2, 0, 254);	// origin marker
	dst_y = 2;
	};

// if we set the image count option now, it will be the
// first to be written when the options are output, which is what we want.
// So we set it now to zero, & change it later.

imagesdone = 0;
status = SetOption(optionout, globalsString, "spriteCount", imagesdone);

return(1);
}



//////////////////////////////////////////////////////////////////////////////////
// SetStandardPalette()
// Set the output file palette here
// If I ever implement auto palette construction, here's where it will be done.
//////////////////////////////////////////////////////////////////////////////////

bool SetStandardPalette()
{
bool status = 0;

char palfilename[CHARBUF];
ZeroMemory(palfilename, CHARBUF * sizeof(char));

Options::Get("options/output/palette", paletteout, NULL);

if(paletteout)
	{
	sprintf(palfilename, "data\\%s", paletteout);
	status = finalimage.pal.LoadFromPcx(palfilename);

	if(!status)
		{
		Error::Fatal("Unable to load palatte file %s\n", palfilename);
		}
	}
else
	{
	Error::Fatal("No palette file specifiedfor output\n");
	}

return(1);
}


//////////////////////////////////////////////////////////////////////////////////
// GetImage()
// Extract imiage bits from image file as specified by .ini file,
// Copy image bits to output file & set output .ini variables.
// GetImage() is called by GetImageFile(), so we assume the files
// are all open OK..
// If imf is zero, it copies the whole image file as a sprite, & ignores Options
//////////////////////////////////////////////////////////////////////////////////

bool GetImage(char * file, int im)
{
char optname[CHARBUF];
bool status = 0;
char * secname = NULL;

int src_x0 = 0;
int src_y0 = 0;
int src_x1 = 0;
int src_y1 = 0;
int src_xO = 0;
int src_yO = 0;
int width  = 0;
int height = 0;

ZeroMemory(optname, CHARBUF * sizeof(char));

if(im == 0)
	{
	// we are taking the whole image, no need for options

	src_x1 = inputimage.width;
	src_y1 = inputimage.height;
	printf("%s...", file);
	}
else
	{
	// Take image from section defined by options file.
	// Identify options file name for image & find section with options file

	sprintf(optname, "%s/global/name%d", file, im);

	Options::Get(optname, secname, NULL);

	if(!secname)
		return(0);
		
	console.Print("%s : %s...", optname, secname);

	// read image coordinate data from options file.

	status = GetOption(file, secname, "x0", src_x0, 0);
	status = GetOption(file, secname, "y0", src_y0, 0);
	status = GetOption(file, secname, "x1", src_x1, 0);
	status = GetOption(file, secname, "y1", src_y1, 0);
	status = GetOption(file, secname, "xO", src_xO, 0);
	status = GetOption(file, secname, "yO", src_yO, 0);

	if (absoluteOrigins)
		{
		src_xO -= src_x0;
		src_yO -= src_y0;
		}
	}

// Check image data is valid

if(src_x1 <= src_x0)
	{
	Error::Fatal("Invalid x1,x0 coordinates\n");
	}

if(src_y1 <= src_y0)
	{
	Error::Fatal("Invalid y1,y0 coordinates\n");
	}

// Set other image info

width  = src_x1 - src_x0;
height = src_y1 - src_y0;

if((src_xO >= width) || (src_xO < 0))
	{
	Error::Warn("error : x origin outside sprite, setting to 0..");
	src_xO = 0;
	}

if((src_yO >= height) || (src_yO < 0))
	{
	Error::Warn("error : y origin outside sprite, setting to 0..");
	src_yO = 0;
	}

// Set up to copy source image to output image
// Need to select between the two styles available.

Rect src_r;
Rect dst_r;

if(outputstyle == OUTPUT_GFXPLUSINIS)
	{
	// check if we need a new row

	if((dst_x+width) > finalimage.width)
		{
		dst_x = 0;
		dst_y += dst_h;
		dst_h = 0;
		}

	// Ok, proceed

	src_r.x0 = src_x0;
	src_r.y0 = src_y0;
	src_r.x1 = src_x0 + width;
	src_r.y1 = src_y0 + height;

	dst_r.x0 = dst_x;
	dst_r.y0 = dst_y;
	dst_r.x1 = dst_x + width;
	dst_r.y1 = dst_y + height;

	if((dst_r.x1 > finalimage.width) || (dst_r.y1 > finalimage.height))
		{
		Error::Warn("Final image too small %s %d\n", file, im);	
		}

	// Copy image

	status = Copy(&inputimage, src_r, &finalimage, dst_r);

	// set copy coordinates for next image

	dst_x += width;

	// Set options file info for image..
	//.. section...

	char newsecname[CHARBUF];

	ZeroMemory(newsecname, CHARBUF * sizeof(char));

	if(im > 0)
		{
		if(prependGroupName)
			{
			sprintf(newsecname, "%s_%s", file, secname);
			}
		else
			{
			sprintf(newsecname, "%s", secname);
			}
		}
	else
		{
		sprintf(newsecname, "%s", file);
		}

	if(outputAbsoluteOrigins)
	{
		src_xO += dst_r.x0;
		src_yO += dst_r.y0;
	}

	status = SetOption(optionout, newsecname, "x0", dst_r.x0);
	status = SetOption(optionout, newsecname, "y0", dst_r.y0);
	status = SetOption(optionout, newsecname, "x1", dst_r.x1);
	status = SetOption(optionout, newsecname, "y1", dst_r.y1);
	status = SetOption(optionout, newsecname, "xO", src_xO);
	status = SetOption(optionout, newsecname, "yO", src_yO);

	//... & global.

	imagesdone += 1;

	char filecountname[CHARBUF];
	ZeroMemory(filecountname, CHARBUF * sizeof(char));
	sprintf(filecountname, "%s%d", fileString, imagesdone + (outputBase0 ? -1 : 0));

	char * fcnameptr = newsecname;
	status = SetOption(optionout, globalsString, filecountname, fcnameptr);

	// All done, next image please :)

	console.Print("..done\n");

	}
else if(outputstyle == OUTPUT_GFXALLINFO)
	{
	// check if we need a new row

	if((dst_x+width+3) > finalimage.width)
		{
		dst_x = 0;
		dst_y += dst_h + 3;
		dst_h = 0;
		}

	if(height > dst_h)
		dst_h = height;

	// Ok, proceed

	src_r.x0 = src_x0;
	src_r.y0 = src_y0;
	src_r.x1 = src_x0 + width;
	src_r.y1 = src_y0 + height;

	dst_r.x0 = dst_x+1;
	dst_r.y0 = dst_y+1;
	dst_r.x1 = dst_x + width  +1;
	dst_r.y1 = dst_y + height +1;

	if(((dst_r.x1+1) > finalimage.width) || ((dst_r.y1+1) > finalimage.height))
		{
		Error::Warn("Final image too small %s %d\n", file, im);	
		}

	// Draw sprite boxes & origin markers

	status = finalimage.DrawRect(dst_x, dst_y, dst_x+width+2, dst_y+height+2, 255);
	status = finalimage.DrawPixel(dst_x + src_xO + 1, dst_y, 254);
	status = finalimage.DrawPixel(dst_x, dst_y + src_yO + 1, 254);

	// Copy image

	status = Copy(&inputimage, src_r, &finalimage, dst_r);

	// set copy coordinates for next image

	dst_x += (width+3) ;

	console.Print("..done\n");

	// we don't use this for this style, but keep up to date anyway

	imagesdone += 1;
	}


if(height > dst_h)
	dst_h = height;

return(1);
}



//////////////////////////////////////////////////////////////////////////////////
// GetImageFile() attempts to open the file indexed by imf as specified in the 
// options.ini file. It calls GetImage() above to extract the individual sprite data
//////////////////////////////////////////////////////////////////////////////////

bool GetImageFile(int imf)
{
bool status = 0;
char optname[CHARBUF];
char varname[CHARBUF];
char imagefile[CHARBUF];
int num_images = 0;
int i=0;
char * filename;

// Get image filename from options file & imf index

ZeroMemory(optname, CHARBUF * sizeof(char));
sprintf(varname, "options/input/file%d", imf);
Options::Get(varname, filename, NULL);

if(!filename)
	return(0);

// load the image's dedicated options file

Options::Load(filename);

ZeroMemory(varname, CHARBUF * sizeof(char));
status = GetOption(filename, "global", "spriteCount", num_images, 0);

// set the absoluteOrigins flag
int value;
status = GetOption(filename, "global", "absoluteOrigins", value, absoluteOriginsDefault ? 1 : 0);
absoluteOrigins = (value != 0);

// set the prependGroupName flag
status = GetOption(filename, "global", "prependGroupName", value, prependGroupNameDefault ? 1 : 0);
prependGroupName = (value != 0);

// .. & the images pcx file

ZeroMemory(imagefile, CHARBUF * sizeof(char));
sprintf(imagefile, "data\\%s.pcx", filename);

status = inputimage.LoadFromPcx(imagefile);

if(!status)
	return(0);

if(num_images == 0)
	{
	// take the whole image file

	status = GetImage(filename, i);
	}
else
	{
	// Extract all the individual sprites in the image file

	for(i=1; i <= num_images; i++)
		{
		status = GetImage(filename, i);
		}
	}

return(1);
}




// function definitions

int main(int argc, char *argv[])
{
bool status = 0;
int i=0;

// check command line

if((argc >= 2) && (strncmp(argv[1], "?", 2)== 0))
	{
	PrintHelpFile();
	return(1);
	}

// Read the options.ini file & get options

status = SetOptions(argc, argv);

// Set the output file palette

status = SetStandardPalette();

// read each input images file, extract all of its individual images (sprites)
// & write into output image and options files

for(i=1; i <= num_imagefiles; i++)
	{
	status = GetImageFile(i);
	}

// Save final image file

status = finalimage.SaveToPcx(imagefileout);

// save final options file

if(outputstyle == OUTPUT_GFXPLUSINIS)
	{
	status = SetOption(optionout, globalsString, "spriteCount", imagesdone);
	Options::Save(optionout);
	}

// byeee

return(1);
}
