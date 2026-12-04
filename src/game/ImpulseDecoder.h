#ifndef IMPULSEDECODER_H
#define IMPULSEDECODER_H

class Player;

class ImpulseDecoder {
public:
	virtual void Add(char impulse) = 0;
	virtual void Store(void) = 0;
};

ImpulseDecoder *CreateImpulseDecoder(Player *p);

#endif
