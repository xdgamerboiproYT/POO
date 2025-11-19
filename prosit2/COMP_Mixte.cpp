#include "COMP_Mixte.h"

namespace NS_COMP
{
	COMP_Mixte::COMP_Mixte(int cleCesar, int cleXor)
	{
		this->oCesar = new COMP_Cesar(cleCesar);
		this->oXor = new COMP_XOR(cleXor);
	}

	COMP_Mixte::~COMP_Mixte()
	{
		delete this->oCesar;
		delete this->oXor;
	}

	std::string COMP_Mixte::chiffrer(const std::string& texte)
	{
		// Exemple : César puis XOR
		return oXor->chiffrer(oCesar->chiffrer(texte));
	}

	std::string COMP_Mixte::dechiffrer(const std::string& texte)
	{
		// Déchiffrement inverse : XOR puis César
		return oCesar->dechiffrer(oXor->dechiffrer(texte));
	}
}
