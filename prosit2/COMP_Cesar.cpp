#include "COMP_Cesar.h"

namespace NS_COMP
{
	COMP_Cesar::COMP_Cesar(int cle)
	{
		this->cle = cle;
	}

	std::string COMP_Cesar::chiffrer(const std::string& texte)
	{
		std::string res;
		for (char c : texte)
			res += c + cle;
		return res;
	}

	std::string COMP_Cesar::dechiffrer(const std::string& texte)
	{
		std::string res;
		for (char c : texte)
			res += c - cle;
		return res;
	}
}
