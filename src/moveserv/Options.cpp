#include "Common.h"
#include "Options.h"

struct IntVar {
	char *name;
	int value;
};

struct StrVar {
	char *name;
	char *value;
};

class BufferList : public vector<char *> {
public:
	~BufferList()
	{
		iterator i;
		for (i = begin(); i != end(); i++)
		{
			char *s = *i;
			delete []s;
		}
	}
};

static BufferList buffers;
static vector<IntVar> intOpts;
static vector<StrVar> strOpts;

static char *Dup(char *s)
{
	char *buf = new char[strlen(s) + 1];
	strcpy(buf, s);
	buffers.push_back(buf);
	return buf;
}

static char *GetLine(char *&line, char *&buffer)
{
	if (*buffer == 0)
		return NULL;
	line = buffer;
	while (true)
	{
		int c = *buffer;
		if (c == '\n')
			break;
		if (c == '\r')
			break;
		if (c == 0)
			break;
		++buffer;
	}
	if (*buffer != 0)
	{
		*buffer = 0;
		++buffer;
		while (true)
		{
			int c = *buffer;
			if ((c != '\r') && (c != '\n'))
				break;
			++buffer;
		}
	}
	else
		*buffer = 0;
	return line;
}

static void DefineString(char *file, char *section, char *name, char *value)
{
	char fullName[512];
	sprintf(fullName, "%s/%s/%s", file, section, name);
	StrVar var;
	var.name = Dup(fullName);
	var.value = value;
	strOpts.push_back(var);
}

static void DefineInteger(char *file, char *section, char *name, int value)
{
	char fullName[512];
	sprintf(fullName, "%s/%s/%s", file, section, name);
	IntVar var;
	var.name = Dup(fullName);
	var.value = value;
	intOpts.push_back(var);
}

void Options::Load(char *file)
{
	char fullName[512];
	sprintf(fullName, "data" DIR_SEP "%s.ini", file);
	FILE *f = fopen(fullName, "rb");
	if (f == NULL)
		return;
	fseek(f, 0, SEEK_END);
	int size = ftell(f);
	fseek(f, 0, SEEK_SET);
	char *buffer = new char[size+1];
	fread(buffer, sizeof(char), size, f);
	buffer[size] = 0;
	fclose(f);
	buffers.push_back(buffer);
	char section[64];
	while (true)
	{
		char *line;
		if (GetLine(line, buffer) == NULL)
			break;
		if (strchr(line, '[') != NULL)
		{
			char *begin = strchr(line, '[');
			char *end = strchr(line, ']');
			if (end != NULL)
			{
				*end = 0;
				strcpy(section, begin+1);
			}
		}
		else if (strchr(line, '=') != NULL)
		{
			char *name = line;
			while (*name == ' ')
				++name;
			char *end = strchr(line, '=') - 1;
			while (*end == ' ')
				--end;
			++end;
			*end = 0;
			line = end + 1;
			if (strchr(line, '"') != NULL)
			{
				char *value = strchr(line, '"') + 1;
				char *end = strchr(value, '"');
				if (end != NULL)
				{
					*end = 0;
					DefineString(file, section, name, value);
				}
			}
			else
			{
				char *begin = strchr(line, '=') + 1;
				int value;
				int count = sscanf(begin, "%d", &value);
				if (count == 1)
					DefineInteger(file, section, name, value);
			}
		}
	}
}

// throw this function away when Set and Save work
void OptionsTest(void)
{
	Options::Set("options/global/x", 5);
	Options::Set("options/global/y", 20);
	Options::Set("options/sect1/label", "label_1");
	Options::Save("options");
}

void Options::Save(char *file)
{
	// for each option that matches the prefix file save
}

void Options::Set(char *name, int value)
{
	// if name doesn't exist, create it

	// save value
}

void Options::Set(char *name, char *value)
{
	// if name doesn't exist, create it

	// save value
}

void Options::Get(char *name, int &value, int defaultValue)
{
	for (unsigned int i = 0; i < intOpts.size(); ++i)
	{
		if (strcmp(intOpts[i].name, name) == 0)
		{
			value = intOpts[i].value;
			return;
		}
	}
	value = defaultValue;
}

void Options::Get(char *name, char *&value, char *defaultValue)
{
	for (unsigned int i = 0; i < strOpts.size(); ++i)
	{
		if (strcmp(strOpts[i].name, name) == 0)
		{
			value = strOpts[i].value;
			return;
		}
	}
	value = defaultValue;
}
