#pragma region Include
#include "Character.hpp"
#include "AMateria.hpp"
#pragma endregion

#pragma region Orthodox_Canonical_Form
// Initialise un personnage sans nom et un inventaire de quatre cases vides.
Character::Character() : Name("")
{
	for (int i = 0; i < 4; i++)
		Inventory[i] = 0;
}

// Initialise le nom fourni et les quatre cases vides de l'inventaire.
Character::Character(std::string const &name) : Name(name)
{
	for (int i = 0; i < 4; i++)
		Inventory[i] = 0;
}

// Copie le nom et clone chaque Materia pour obtenir un inventaire independant.
Character::Character(const Character& other) : Name(other.Name)
{
	for (int i = 0; i < 4; i++)
	{
		if (other.Inventory[i])
			// clone() cree une nouvelle Materia du meme type. Copier seulement le
			// pointeur ferait partager l'objet et provoquerait un double delete.
			Inventory[i] = other.Inventory[i]->clone();
		else
			Inventory[i] = 0;
	}
}

// Libere toutes les Materias encore presentes dans l'inventaire.
Character::~Character()
{
	for (int i = 0; i < 4; i++)
		delete Inventory[i];
}

// Remplace le nom, libere l'ancien inventaire puis clone celui de l'autre personnage.
Character& Character::operator=(const Character& other)
{
	if (this != &other)
	{
		Name = other.Name;
		for (int i = 0; i < 4; i++)
		{
			delete Inventory[i];
			Inventory[i] = 0;
		}
		for (int i = 0; i < 4; i++)
		{
			if (other.Inventory[i])
				// Meme copie profonde que dans le constructeur de copie.
				Inventory[i] = other.Inventory[i]->clone();
		}
	}
	return (*this);
}
#pragma endregion

#pragma region Member_Functions
// Retourne le nom du personnage par reference constante.
std::string const&	Character::getName() const
{
	return (Name);
}

// Range la Materia dans la premiere case libre en ignorant les pointeurs nuls ou deja equipes.
void Character::equip(AMateria* m)
{
	if (m)
	{
		// On verifie d'abord que cette adresse n'est pas deja dans l'inventaire,
		// sinon le meme objet pourrait etre delete plusieurs fois.
		for (int i = 0; i < 4; i++)
		{
			if (Inventory[i] == m)
				return;
		}
		// Si la Materia n'est pas deja equipee, on la range dans la premiere
		// case vide. Si l'inventaire est plein, la fonction ne fait rien.
		for (int i = 0; i < 4; i++)
		{
			if (Inventory[i] == 0)
			{
				Inventory[i] = m;
				return ;
			}
		}
	}
}

// Vide la case indiquee sans detruire la Materia ; son adresse doit etre conservee ailleurs.
void Character::unequip(int idx)
{
	if (idx >= 0 && idx <= 3)
	{
		// On retire la Materia de l'inventaire sans la delete, comme l'impose le sujet.
		// Son adresse doit avoir ete sauvegardee ailleurs pour pouvoir la liberer plus tard.
		Inventory[idx] = 0;
	}
}

// Utilise la Materia sur la cible si l'indice est valide et la case occupee.
void Character::use(int idx, ICharacter& target)
{
	if (idx >= 0 && idx <= 3 && Inventory[idx])
	{
		// Character choisit la case, puis la Materia execute elle-meme son action
		// sur target. Le test evite un acces invalide ou un appel sur une case vide.
		Inventory[idx]->use(target);
	}
}
#pragma endregion
