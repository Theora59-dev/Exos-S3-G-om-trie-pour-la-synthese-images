#include <complex>
#include <outils/vecteur_2d.h>

#include <cmath>
#include <sstream>

// Constructeurs : les arguments par défaut restent dans le header uniquement
Vecteur2D::Vecteur2D(double x, double y) : x(x), y(y) {}
Vecteur2D::Vecteur2D(const Vecteur2D &v) : x(v.x), y(v.y) {}

const Vecteur2D Vecteur2D::creePolaire(const double &theta) {
	return Vecteur2D(cos(theta), sin(theta));
}

/*
 * Calcul l'angle orienté this -> vec explimé en radians
 * Résultat Compris entre [PI ; -PI]
 */
// double Vecteur2D::angle_oriente_entre(const Vecteur2D &vec) const {
// 	return atan2(this->determinant(vec), this->scalaire(vec));
// }
double Vecteur2D::angle_oriente_entre(const Vecteur2D &vec) const {
	double this_vec_scalaire = this->norme() * vec.norme();
	double cos_alpha = this->scalaire(vec) / this_vec_scalaire;
	double sinalpha = this->determinant(vec) / this_vec_scalaire;

	return atan2(this->determinant(vec), this->scalaire(vec));
}

double Vecteur2D::determinant(const Vecteur2D &vec) const {
	return this->x * vec.y - this->y * vec.x;
}

double Vecteur2D::norme_carre() const { return this->scalaire(*this); }
double Vecteur2D::norme() const { return sqrt(this->norme_carre()); }
Vecteur2D::operator std::string() const {
	std::ostringstream oss;
	oss << "Vecteur2D(x=" << x << ", y=" << y << ")";
	return oss.str();
}

// Fonction libre déclarée friend dans le header -> pas de "Vecteur2D::"
std::ostream &operator<<(std::ostream &o, const Vecteur2D &v) {
	return o << static_cast<std::string>(v);
}

const Vecteur2D Vecteur2D::operator+(const Vecteur2D &v) const {
	return Vecteur2D(this->x + v.x, this->y + v.y);
}
const Vecteur2D Vecteur2D::operator-() const { return Vecteur2D(-this->x, -this->y); }

Vecteur2D operator*(double a, const Vecteur2D &v) { return v * a; }
Vecteur2D Vecteur2D::operator*(double a) const { return Vecteur2D(this->x * a, this->y * a); }
Vecteur2D operator-(const Vecteur2D &v1, const Vecteur2D &v2) { return v1 + -v2; }

const Vecteur2D Vecteur2D::operator^(const Vecteur2D &v) const {
	return Vecteur2D(this->x * v.x - this->y * v.y, this->x * v.y + this->y * v.x);
}

Vecteur2D &Vecteur2D::operator+=(const Vecteur2D &v) {
	this->x += v.x;
	this->y += v.y;
	return *this;
}

Vecteur2D &Vecteur2D::operator-=(const Vecteur2D &v) {
	this->x -= v.x;
	this->y -= v.y;
	return *this;
}

Vecteur2D &Vecteur2D::operator*=(const Vecteur2D &v) {
	this->x *= v.x;
	this->y *= v.y;
	return *this;
}

Vecteur2D &Vecteur2D::operator^=(const Vecteur2D &v) {
	*this = *this ^ v;
	return *this;
}

double Vecteur2D::scalaire(const Vecteur2D &v) const { return this->x * v.x + this->y * v.y; }

double Vecteur2D::magnitude() const { return sqrt(pow(this->x, 2) + pow(this->y, 2)); }
Vecteur2D Vecteur2D::rotationQuartGauche() const { return Vecteur2D(-this->y, this->x); }

Vecteur2D Vecteur2D::rotationQuartDroite() const { return Vecteur2D(this->y, -this->x); }
Vecteur2D Vecteur2D::rotation(double angle_radian) const {
	return *this ^ creePolaire(angle_radian);
}
