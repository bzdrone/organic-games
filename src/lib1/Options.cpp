//////////////////////////////////////////////////////////////////
//
// Options.cpp
//
// Version 3.0
//
// An options storage module for Drone's 
// Organic Software 
// 
// By : Steve.
//
// Date 21 May 2000
//
// This code is all public domain - use it in what you want
// for free, as long as its not criminal.
// You use it at your own risk - I accept no liability
// for any damage caused by this code, accidentally, or otherwise.
//
//////////////////////////////////////////////////////////////////


//////////////////////////////////////////////////////////////////
// Performance notes
// This code will set roughly 60000 variables in about 3 seconds
// on my P3-550, with 192 MB RAM.
//////////////////////////////////////////////////////////////////


// Time Developing - ish
// Sat 6 May - 4 Hours
// Sun 7 May - 5 Hours
// Tue       - 2 Hours
// Thu 18 May- 2 Hours
// Fri 20 May - 2 Hours
// Sat 21 May - 5 Hours
// Sun 22 May - 4 Hours
// Total        28 Hours
// Plus 8, minus 4, or thereabouts....

#include "Common.h"
#include "Options.h"
#include "Log.h"
#include "error.h"

Log err("console");

///////////////////////////////////////////////////
// Generic Stuff
///////////////////////////////////////////////////

typedef unsigned long ulong;


// An attempt to speed up by reducing unnecessary memsets
// doesn't gain much in this particular implementation though

//#define ZeroString(str, len) memset((void *) (str), (int)0, (size_t)(len))
#define ZeroString(str, len) str[0] = 0

// str fn wrappers. gdb on optware doesnt like
size_t Strlen(const char *str)
{
  return strlen(str);
}

char *Strstr(char *str, const char *pat)
{
  return strstr(str, pat);
}

void Strcat(char *str1, char *str2)
{
  strcat(str1, str2);
}

void Strncat(char *str1, char *str2, size_t n)
{
  strncat(str1, str2, n);
}

void Strcpy(char *str1, const char *str2)
{
  strcpy(str1, str2);
}

void Strncpy(char *str1, const char *str2, size_t n)
{
  strncpy(str1, str2, n);
}

void Memset(void *ptr, int v, size_t sz)
{
  memset(ptr, v, sz);
}

char *NewChar(size_t sz)
{
  return new char[sz];
}

int Strcmp(const char *str1, const char *str2)
{
  return strcmp(str1, str2);
}

///////////////////////////////////////////////////
//
// TextBuffer Class
// Used to parse data loaded from text file.
//
///////////////////////////////////////////////////

class TextBuffer {
  
public:
  
  // Constructor, Destructor
  
  TextBuffer();
  ~TextBuffer();
  
  // Dummys for c++
  
  TextBuffer(TextBuffer & rhs);
  TextBuffer & operator= (TextBuffer & rhs);
  
  // Our Functions
  
  bool Clean();
  bool LoadFromFile(char * filename);
  bool NextLine();
  
  // Our Data
  
  char * d;
  char * l;
  ulong dsize;
  ulong lsize;
  ulong len;
  ulong pos;
};

TextBuffer::TextBuffer() :
  d(NULL) , l(NULL),
  dsize(0), lsize(0),
  len(0)  , pos(0)
{
}


TextBuffer::~TextBuffer()
{
  Clean();
}


bool TextBuffer::Clean()
 {
   if(d)
     delete[] d;
   
   if(l)
     delete[] l;
   
   dsize = 0;
   lsize = 0;
   len = 0;
   pos = 0;
   
   return true;
 }


bool TextBuffer::LoadFromFile(char * filename)
{
  if(!filename)
    return false;
  
  Clean();
  
  FILE * fp = NULL;
  
  fp = fopen(filename, "rb");
  
  if(!fp) {
    // Error
    err.Print("Error loading Textbuffer from file %s\n", filename);
    return(0);
  }
  
  // get the file size
  
  fseek(fp, 0, SEEK_END);
  dsize = ftell(fp);
  fseek(fp, 0, SEEK_SET);
  
  // Allocate the memory
  
  d = NewChar(dsize+2);
  
  if(!d) {
    // Error
    err.Print("Error Allocating Memory for file %s\n", filename);
  }
  
  memset(d, dsize+2, 0);
  
  int numchars = 0;
  
  numchars = fread(d, sizeof(char), dsize, fp);
  
  fclose(fp);
  
  if(numchars != dsize) {
    // Error, whole file not read.
    err.Print("Error Reading TextBuffer from file %s\n", filename);
  }
  
  return(1);
}


bool TextBuffer::NextLine()
 {
   if(!d)
     return(0);

   ulong start = pos;

   if(!l)
     {
       pos = 0;
       lsize = 0;
     }

   len = 0;

   // Check for preceeding \n's

   while(1)
     {
       if(pos >= dsize)
	 {
	   if(len == 0)
	     return(0);
		 else
		   break;		
	 }

       char temp = d[pos];

       if((temp == '\n') || (temp == '\r') || (temp == '\0'))
	 {
	   pos += 1;
	   break;
	 }

       pos += 1;
       len += 1;
     }

   // trim off surplus \n's & \r's

   while((d[pos] == '\n') || (d[pos] == '\r'))
     {
       pos += 1;
     }

   // found a new \n, so create new line

   if(len > lsize)
     {
       // need a new line buffer, this one is too short

	 if(l)
	   delete[] l;

	 l = new char[len+2];

	 if(!l)
	   return(0);

	 lsize = len;
     }

   memset(l, lsize+2, 0);
   Strncpy(l, &(d[start]), len);

   return(1);
 }





 ///////////////////////////////////////////////////
 //
 // OpVariable Class
 //
 // Used to store the value of any type of
 // option variable
 //
 ///////////////////////////////////////////////////


 enum {
   OPVAR_INT = 1,
   OPVAR_FLOAT,
   OPVAR_STRING
 };


 class OpVariable {

 public:

   // Constructor / Destructor

   OpVariable();
   ~OpVariable();


   // Dummies for c++

   OpVariable(OpVariable & rhs);
   OpVariable & operator= (OpVariable & rhs);


   // Our Functions

   bool Clean();

   bool SetInt(int x);
   bool SetFloat(float x);
   bool SetString(char * str);

   bool IsInt();
   bool IsFloat();
   bool IsString();

   bool GetInt(int * pint);
   bool GetFloat(float * pfloat);
   bool GetString(char ** pstring);

   // Data

 private:

   int      int_v;
   float    float_v;
   char *   char_v;
   ulong type;
 };


 OpVariable::OpVariable() : int_v(0), float_v(0), char_v(NULL), type(0)
 {
 }



 OpVariable::~OpVariable()
 {
   Clean();
 }


 bool OpVariable::Clean()
 {
   if(type == OPVAR_STRING)
     {
       if(char_v)
	 {
	   delete[] char_v;
	 }	
     }

   int_v = 0;
   char_v = NULL;
   type = 0;

   return(1);
 }


 bool OpVariable::SetInt(int x)
 {
   Clean();

   type = OPVAR_INT;
   int_v = x;
   return(1);
 }

 bool OpVariable::SetFloat(float x)
 {
   Clean();

   type = OPVAR_FLOAT;
   float_v = x;
   return(1);
 }


 bool OpVariable::SetString(char * str)
 {
   Clean();

   if(!str)
     return(0);

   bool status = 0;
   int len = Strlen(str);

   if(len >= 0)
     {
       char_v = NewChar(len+2);

       if(char_v)
	 {
	   Memset(char_v, 0, len+2);
	 }
       Strncpy(char_v, str, len);
       type = OPVAR_STRING;
       int_v = 0;
       status = 1;
     }

   return(status);
 }



 bool OpVariable::IsInt()
 {
   return(type == OPVAR_INT);
 }


 bool OpVariable::IsFloat()
 {
   return(type == OPVAR_FLOAT);
 }


 bool OpVariable::IsString()
 {
   return(type == OPVAR_STRING);
 }


 bool OpVariable::GetInt(int * pint)
 {
   if(type != OPVAR_INT)
     return(0);
   
   if(pint)
     {
       *pint = int_v;
     }
   return(1);
 }	


 bool OpVariable::GetFloat(float * pfloat)
 {
   if((type != OPVAR_FLOAT) && (type != OPVAR_INT))
     return(0);
   
   if (!pfloat)
     return 1;
   
   if(type == OPVAR_FLOAT)
     {
       *pfloat = float_v;
     }
   else if (type == OPVAR_INT)
     {
       *pfloat = (float)int_v;
   }
   return(1);
 }


 bool OpVariable::GetString(char ** pstring)
 {
   if(type != OPVAR_STRING)
     return(0);
   
   if(pstring)
     {
       *pstring = char_v;
     }
   return(1);
 }


 //////////////////////////////////////////////////////////
 //	Dictionary List Template
 //  DictList
 //////////////////////////////////////////////////////////

 ulong DictListHashName(char * name)
 {
   char * p = name;
   ulong hash = 1;
   
   while(*p != 0)
     {
       hash += *p;
       p += 1;
     }
   
   return(hash);
 }



 template <class T>
 class DictList {
   
 public:

   
   // Constructor / Desructor
   
   DictList();
   ~DictList();
   
   // Dummmies
   
   DictList(DictList<T> & rhs);
   DictList & operator= (DictList<T> & rhs);
   
   
   // The functions we actually want
   
   bool Clean();
   T * ToName(char * name);
   T * ToHead(char ** name = NULL);
   T * ToNext(char ** name = NULL);
   T * Append(char * name);
   
   bool DeleteItem();
   
 private:
   
   struct DictListNode {
     char * name;
     ulong hash;
     DictListNode * prev;
     DictListNode * next;
     T           data;
   };
   
   DictListNode * head;
   DictListNode * tail;
   DictListNode * here;

 };

template <class T>
DictList<T>::DictList() : head(NULL), tail(NULL)
{
}


template <class T>
DictList<T>::~DictList()
{
  Clean();
}


template <class T>
bool  DictList<T>::DeleteItem()
{
  if(!here)
    return(0);
  
  //if(here->name)
  //	err.Print("Deleting %s\n", here->name);
  
  if(here == head)
    {
      // We blow away the head
      
      if(here->next == NULL)
	{
	  // the last element
	  
	  if(here->name)
	    delete[] here->name;
	  
	  delete here;
	  head = NULL;
	  tail = NULL;
	  here = NULL;
	}
      else
	{
	  head = here->next;
	  head->prev = NULL;
	  
	  if(here->name)
	    delete[] here->name;
	  
	  delete here;
	  here = head;
	}
    }
  else if (here == tail)
    {
      // we blow away the tail	
      
      if(here->prev == NULL)
	{
	  // Error - we are at head !
	  
	  err.Print("Missed the Head in DictList<T>::DeleteItem\n");
	  return(0);
	}
      else
	{
	  tail = here->prev;
	  tail->next = NULL;
	  
	  if(here->name)
	    delete[] here->name;
	  
		 delete here;
		 here = tail;
	}
    }
  else
    {
      // we are in the middle
      
      DictListNode * ptarget = here;
      here->prev->next = here->next;
      here->next->prev = here->prev;
      here = here->prev;
      
      if(ptarget->name)
	delete[] ptarget->name;
      
      delete ptarget;
    }
  
  return(1);
}



template <class T>
bool DictList<T>::Clean()
{
  bool status = 0;
  
  ToHead();
  
  while (head != NULL)
    {
      status = DeleteItem();
    }
  
  return(1);
}


template <class T>
T * DictList<T>::ToName(char * name)
{
  int istatus = 0;
  T * pdata = NULL;
  ulong hash = 0;
  
  hash = DictListHashName(name);
  
  ToHead();
  
  while (here != NULL) {
    if(hash == here->hash) {
      istatus = Strcmp(here->name, name);
      
      if(istatus == 0) {
	pdata = &(here->data);
	break;
      }
    }
    ToNext();
  }
  
  return(pdata);
}


template <class T>
T * DictList<T>::ToHead(char ** name)
{
  T * pdata = NULL;
  
  here = head;
  
  if(here)
    pdata = &(here->data);
  
  if(name && here)
    {
      *name = here->name;
    }
  
  return(pdata);
}




template <class T>
T * DictList<T>::ToNext(char ** name)
{
  T * pdata = NULL;
  
  if(here)
    {
	 here = here->next;
    }
  
  if(here)
    {
      pdata = &(here->data);
      
      if(name)
	*name = here->name;
    }
  
  return(pdata);
}		



template <class T>
T * DictList<T>::Append(char * name)
{
  if(!name)
    return(NULL);
  
  DictListNode * pentry = NULL;
  T * pdat = NULL;
  
  // check to see if our entry is already in
  // if so just return it
  
  //pdat = ToName(name);
  
  if(!pdat) {
    // OK, we need a new entry
    
    pentry = new DictListNode;
    
    if(!pentry)
      return(NULL);
    
    // Give the new entry a name;
    
    int len = Strlen(name);
    
    if(len < 0)
      {
	delete pentry;
	return(0);
      }
    
    pentry->name = NewChar(len+2);
    
    if(!(pentry->name))
      {
	delete pentry;
	return(0);
      }
    
    
    Memset(pentry->name, 0, len+2);
    Strncpy(pentry->name, name, len);			
    pentry->hash = DictListHashName(pentry->name);
    
    if(!head)
      {
	// its our first
	
	head = pentry;
	tail = pentry;
	pentry->prev = NULL;
	pentry->next = NULL;
	pdat = &(tail->data);
      }
    else
      {
	// add to end of list
	
	pentry->next = NULL;
	pentry->prev = tail;
	tail->next = pentry;
	tail = pentry;
	pdat = &(tail->data);
      }
  }	// end if !pdat
  
  return(pdat);
}






























//////////////////////////////////////////////////////////////////
//	Globals
//////////////////////////////////////////////////////////////////


typedef DictList<OpVariable> OpSection;
typedef DictList<OpSection>  OpFile;
typedef DictList<OpFile>	 OpFileList;

OpFileList ofl;

//////////////////////////////////////////////////////////////////
//	Private Functions
//////////////////////////////////////////////////////////////////

#define NAMELEN 64


//////////////////////////////////////////////////////////////////
// SplitName 
// This function splits the option name string into
// its 3 components of file, section and variable name. 
//////////////////////////////////////////////////////////////////


bool SplitName(char * name, char * filename, char * sectname, char * varname)
{
if(!name)
	return(0);

char * t = NULL;

// strtok seems to change the name it is passed
// so we need a copy of name

char n[NAMELEN*4];
ZeroString(n, NAMELEN*4);
strncpy(n, name, (NAMELEN*4)-1);

// Get the file name ...

t = strtok(n, "/");

if(!t)
	return(0);

strncpy(filename, t, NAMELEN-1);

//... the section name...

t = strtok(NULL, "/");

if(!t)
	return(0);

strncpy(sectname, t, NAMELEN-1);

// ... & the variable name

t = strtok(NULL, "/");

if(!t)
	return(0);

strncpy(varname, t, NAMELEN-1);

return(1);
}


//////////////////////////////////////////////////////////////////
// GetOpFilePtr 
// This function gets a pointer to an options file from the list
// It does not create one if the searched for file isn't there. 
//////////////////////////////////////////////////////////////////


OpFile * GetOpFilePtr(char * name)
{
char fil_n[NAMELEN];
bool status = 0;

OpFile *     pfile = NULL;

ZeroString(fil_n, NAMELEN);

status = SplitName(name, fil_n, NULL, NULL);

if(!status)
	return(NULL);

return(pfile);
}



//////////////////////////////////////////////////////////////////
// GetOpVariablePtr 
// This function gets a pointer to an options variable list
// If cancreate is set to 1, it will create one if no match is found. 
//////////////////////////////////////////////////////////////////


OpVariable * GetOpVariablePtr(char * file, char * sect, char * var, bool cancreate = 0)
{

  OpFile *     pfile = NULL;
  OpSection *  psect = NULL;
  OpVariable * pvar  = NULL; 
  
   
  pfile = ofl.ToName(file);
  
  if((!pfile) && cancreate) {
    pfile = ofl.Append(file);
  }

  if(!pfile)
    {
      return(NULL);
    }
  
  // Ok, we have the file, find the section
  
  psect = pfile->ToName(sect);
  
  if((!psect) && cancreate)
    {
      psect = pfile->Append(sect);
    }
  
  if(!psect)
    {
      return(NULL);
    }
  
  // We have the section, find the variable
  
  pvar = psect->ToName(var);
  
  if((!pvar) && cancreate)
    {
      pvar = psect->Append(var);
    }
  
  if(!pvar)
    {
      return(NULL);
    }
  
  return(pvar);
}

///////////////////////////////////////////////////////
// CleanString
// Used to remove spaces and tabs from around string
// It does mess with the string passed to it, so beware.
///////////////////////////////////////////////////////

char * CleanString (char * string)
{
if(!string)
	return(NULL);

char * str = string;

while ((str[0] == ' ' ) || (str[0] == '\t') || 
	   (str[0] == '\n') || (str[0] == '\r') )
	{
	str += 1;
	}

int l = 0;

while (1)
	{
	l = Strlen(str);
	
	if(l == 0)
		return(NULL);

	if(	(str[l-1] == ' ' ) || (str[l-1] == '\t') || 
		(str[l-1] == '\n') || (str[l-1] == '\r') )
		{
		str[l-1] = 0;
		}
	else
		{
		break;
		}
	}	
return(str);
}


///////////////////////////////////////////////////////
// Some globals used to store results of SplitString
// And a function to initialise them.
// Saves wear and tear on the stack.
///////////////////////////////////////////////////////

char fil_n[NAMELEN];
char sec_n[NAMELEN];
char var_n[NAMELEN];

void ZeroNames()
{
ZeroString(fil_n, NAMELEN);
ZeroString(sec_n, NAMELEN);
ZeroString(var_n, NAMELEN);
}



//////////////////////////////////////////////////////////////////
//	Options Class
//////////////////////////////////////////////////////////////////


void Options::Load(char *file)
{
  char section[NAMELEN];
  TextBuffer t;
  bool status = 0;
  int len = 0;
  int count = 0;
  OpVariable * pvar  = NULL;
  
  // make the filename
  
  char f[NAMELEN];
  ZeroString(f, NAMELEN);
  Strcpy(f, "data" PATH_SEP); 
  Strncat(f, file, NAMELEN-10);
  Strcat(f, ".ini");
  
  // Open the file
  
  status = t.LoadFromFile(f);
  
  if(!status) {
    // Error
    
    err.Print("Could not open Options file %s\n", f);
    return;
  }
  
  char * varname  = NULL;
  char * varvalue = NULL;
  
  while(1) {
    status = t.NextLine();
    
    if(!status)
      break;
    
    if(t.len == 0)
      continue;
    
    // Parse the line
    
    varname = t.l;
    varname = CleanString(varname);
    
    if(varname[0] == ';')
      {
	// We have a comment
	continue;
      }

    if(varname[0] == '[')
      {
	// We have a new section
	
	varname += 1;
	varvalue = Strstr(varname, "]");
	
	if(varvalue)
	  {
	    // Section name found OK, so set global
	    
	    *varvalue = 0;
	    
	    ZeroString(section, NAMELEN);
	    Strncpy(section, varname, NAMELEN-1);
	  }		
	
	continue;
      }

    // The line wasn't a legit section
    // so check if its a variable
    
    varvalue = Strstr(varname, "=");
    
    if(!varvalue)
      continue;
    
    // OK, its a variable & we have the split point.
    
    *varvalue = 0;	// seals off the end of varname
    varvalue += 1;
    
    // remove leading & trailing spaces
    
    varname  = CleanString(varname);
    varvalue = CleanString(varvalue);
    
    if(varvalue[0] == '"')
      {
	// its a string, lose the quotes
	
	varvalue += 1;
	
	len = Strlen(varvalue);
	
	while(1)
	  {
	    len -= 1;
	    
	    if(len <= 0)
	      {
		varvalue = NULL;
		break;
	      }
	    
	    if(varvalue[len] == '"')
	      {
				// found end of string
		
		varvalue[len] = 0;
		break;
	      }
	    else
	      {
		varvalue[len] = 0;
	      }					
	  }
	
	// Quotes removed, so save string
	
	pvar  = GetOpVariablePtr(file, section, varname, 1); 
	
		if(pvar)
		  {
		    pvar->SetString(varvalue);
		  }
      }	// end if varvalue[0] is string
    else
      {
	// variable must be a number

	len = 0;
	count = sscanf(varvalue, "%d", &len);
	
	pvar  = GetOpVariablePtr(file, section, varname, 1); 
	
	if(pvar)
			{
			  pvar->SetInt(len);
			}
      }
  }	// end while(1)
  
}



void Options::Save(char *file)
{
// for each option that matches the prefix file save

OpFile *     pfile = NULL;
OpSection *  psect = NULL;
OpVariable * pvar  = NULL; 

bool status = 0;
int istatus = 0;
bool isint = 0;

FILE * fp = NULL;

ulong i = 0;
ulong j = 0;

// Check we are storing this name

pfile = ofl.ToName(file); 

if(!pfile)
	{
	// no file to save
	return;
	}

// Ok, we have data, so open a file

char f[NAMELEN];
ZeroString(f, NAMELEN);
Strcpy(f, "data" PATH_SEP); 
Strncat(f, file, NAMELEN-10);
//strcat(f, "_");				// lose this line once it works
Strcat(f, ".ini");

fp = fopen(f, "w");

if(!fp)
	{
	// Error, can't open file ?
	err.Print("Could not open Options::Save file %s\n", f);
	return;
	}

// save each section in the file

char * sectname = NULL;

psect = pfile->ToHead(&sectname);

while (psect != NULL)
	{
	// print the section head

	if(sectname)
		{
		fprintf(fp, "[%s]\n", sectname);
		}
	else
		{
		fprintf(fp, "[XXXX]");
		}

	// save each variable in section

	char * varname = NULL;

	pvar = psect->ToHead(&varname);

	while (pvar != NULL)
		{
		int    var_int  = 0;
		float var_float = 0;
		char * var_char = 0;

		status = pvar->IsInt();

		if(pvar->IsInt())
			{
			status = pvar->GetInt(&var_int);

			if((status) && (varname))
				{
				fprintf(fp, "%s = %d\n", varname, var_int);
				}
			else
				{
				// error
				fprintf(fp, "ERROR !!!\n");
				}
			}								
		else if(pvar->IsFloat())
			{
			status = pvar->GetFloat(&var_float);

			if((status) && (varname))
				{
				fprintf(fp, "%s = %f\n", varname, var_float);
				}
			else
				{
				// error
				fprintf(fp, "ERROR !!!\n");
				}
			}								
		else if (pvar->IsString())
			{
			status = pvar->GetString(&var_char);

			if((status) && (varname))
				{
				fprintf(fp, "%s = \"%s\"\n", varname, var_char);
				}
			else
				{
				// error
				fprintf(fp, "ERROR !!!\n");
				}
			}	// end if pvar->IsInt

		pvar = psect->ToNext(&varname);

		}	// end while pvar
		
	// separate end of section
		
	fprintf(fp, "\n");

	psect = pfile->ToNext(&sectname);

	}	// end while psect

fclose(fp);
return;
}


void Options::Get(char *name, int &value, int defaultValue)
{
  bool status = 0;
  OpVariable * pvar  = NULL; 
  
  ZeroNames();
  status = SplitName(name, fil_n, sec_n, var_n);
  
  if(!status)
    return;
  
  pvar  = GetOpVariablePtr(fil_n, sec_n, var_n, 0); 

  status = 0;
  
  if(pvar)
    status = pvar->GetInt(&value);
  
  if(!status)
    value = defaultValue;		
}


void Options::Get(char *name, float &value, float defaultValue)
{
  bool status = 0;
  OpVariable * pvar  = NULL; 
  
  ZeroNames();
  status = SplitName(name, fil_n, sec_n, var_n);
  
  if(!status)
    return;
  
  pvar  = GetOpVariablePtr(fil_n, sec_n, var_n, 0); 
  
  status = 0;
  
  if(pvar)
    status = pvar->GetFloat(&value);
  
  if(!status)
    value = defaultValue;		
}


void Options::Get(char *name, char *&value, char *defaultValue)
{
  bool status = 0;
  OpVariable * pvar  = NULL;
  
  ZeroNames();
  status = SplitName(name, fil_n, sec_n, var_n);
  
  if(!status)
	return;
  
  pvar  = GetOpVariablePtr(fil_n, sec_n, var_n, 0); 
  
  
  status = 0;
  
  if(pvar)
    status = pvar->GetString(&value);
  
  if(!status)
    value = defaultValue;		
  
}


void Options::Set(char *name, int value)
{
  if(!name)
    return;
  
  bool status = 0;
  OpVariable * pvar = NULL;
  
  ZeroNames();
  status = SplitName(name, fil_n, sec_n, var_n);
  
  if(!status)
    return;
  
  pvar  = GetOpVariablePtr(fil_n, sec_n, var_n, 1); 
  
  if(!pvar) {
    // error
    err.Print("Could not get variable pointer to option %s\n", name);
    
    return;
  }
  
  pvar->SetInt(value);
}


void Options::Set(char *name, char * value)
{
  if(!name)
    return;

  bool status = 0;
  OpVariable * pvar = NULL;
  
  ZeroNames();
  status = SplitName(name, fil_n, sec_n, var_n);
  
  if(!status)
    return;
  
  pvar  = GetOpVariablePtr(fil_n, sec_n, var_n, 1); 
  
  if(!pvar) {
    // error
    err.Print("Could not get variable pointer to option %s\n", name);
    return;
  }
  
  pvar->SetString(value);
}


void Options::Clear(char * file)
{
  if(!file)
    return;
  
  OpFile * pfile = NULL;
  pfile = ofl.ToName(file); 
  
  if(pfile) {
    ofl.DeleteItem();
  }
  
}

