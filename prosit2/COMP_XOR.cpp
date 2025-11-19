#include "COMP_XOR.h"

namespace NS_COMP
{
	COMP_XOR::COMP_XOR(int cle)
	{
		this->cle = cle;
	}

	std::string COMP_XOR::chiffrer(const std::string& texte)
	{
		std::string res;
		for (char c : texte)
			res += c ^ cle; // opération XOR
		return res;
	}

	std::string COMP_XOR::dechiffrer(const std::string& texte)
	{
		// XOR est symétrique, même opération pour déchiffrer
		return chiffrer(texte);
	}
}
