#include "Common.h"
#include "Error.h"

void Error::Info(char *msg, ...)
{
}

void Error::Warn(char *msg, ...)
{
}

void Error::Fatal(char *msg, ...)
{
  fprintf(stderr, msg);
  abort();
}

