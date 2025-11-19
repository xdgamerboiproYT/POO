#pragma once
#include <string>

namespace NS_COMP
{
	class COMP_Cesar
	{
	private:
		int cle;
	public:
		COMP_Cesar(int);
		std::string chiffrer(const std::string&);
		std::string dechiffrer(const std::string&);
	};
}
