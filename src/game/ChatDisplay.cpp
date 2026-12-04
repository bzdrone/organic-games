#include "Common.h"

#include "Display.h"
#include "Input.h"

class ChatDisplay : public Display {
public:
	ChatDisplay() : Display("Chat")
	{
	}

	void Send(char *msg)
	{
	}

	virtual void Sample(void)
	{
		if (input->eoln)
			Send(input->line);
	}
};

static ChatDisplay chatDisplay;
