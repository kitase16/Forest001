#include <iostream>
#include <random>
//#include <cstdint>
//#include <array>
#include <conio.h>

//make_unsigned template is die before?

enum class Op : int {
	None,
	Halt,
	Stop,
	No,
	Yes,
	End,
	Start,
	forward,
	back,
	bash,
	hit,
	stomp,
	left,
	right,
	down,
	up,
	jamp,
	naname,
	get,
	set,
	seek,
	plus,
	minus,
	power,
	div,
	mod,
	ZE,
	HI,
	FU,
	NA,
	YA,
	MU,

	MaxNims,
};
std::minstd_rand mr(0);
std::uniform_int_distribution<int> UI(static_cast<int>(Op::None), static_cast<int>(Op::MaxNims));

enum class Move :char {
	None,
	Halt,
	forward,
	back,
	bash,
	left,
	right,
	get,
	set,
	see,
	MaxNims,
};

//#pragma warning(disable : 4200)
//#pragma error(disable : 2597)
/** /
template<class T>
struct Array {
public:
	const std::int8_t size=16;
	T Index[size];
};

template <class T,std::size_t Size>
Array<T> MakeArray() {
	Array<T> A{ Size };

	return A;
}
/* */

int KeyIn() {
	if (_kbhit()) {
		return _getch();
	}
	return -1;
}


bool Be(Op o) {
	std::cout <<"Be:" <<static_cast<int>(o) << std::endl;
	std::uniform_int_distribution<int> u(false, true);
	bool b = u(mr);
	std::cout <<(b?"true":"false") << std::endl;
	return b;
}

int MakeMove(void) {

	int K = KeyIn();
	int M = 0;

	do {

		if (K == '+') { M += 1; M %= 40; }
		if (K == '-') { M -= 1; M = ((M+40)%40); }
		if (K == 27) { exit(-1); }
		std::cout << static_cast<int>(Move::None) + M << std::endl;
		if (static_cast<int>(Move::forward) == static_cast<int>(Move::None) + M) { std::cout << "forward!" << std::endl; }
		if (static_cast<int>(Move::back) == static_cast<int>(Move::None) + M) { std::cout << "Back!" << std::endl; }

		K = _getch();	

	} while (K != ' ');

	return static_cast<int>(static_cast<char>(Move::None) + M);

}



bool Move(int board[40]) {
	int S = 40;
	int C = 20;

	do {

		auto m = MakeMove();

		if (m == static_cast<int>(Move::forward)) { C++; C = C % 40; std::cout << "Move Forward!" << std::endl; }
		if (m == static_cast<int>(Move::back)) { C--; C = (C + 40) % 40; std::cout << "Move Back!" << std::endl; }
		if (m == static_cast<int>(Move::bash)) {
			std::cout << "Bash" << std::endl;
			auto B = board[C];
			if (Be(static_cast<Op>(B)) && B == static_cast<int>(Op::End)) {
				break;
			}

		}
	} while (true);

	return false;
}


int main() {
	const int Size = 40;
	int Bord[Size] = {};

	auto rs= mr();

	mr.seed(rs);

	for (auto& o : Bord) {
		o = UI(mr);
	}

	Move(Bord);

	std::cout << "End!" << std::endl;

	return 0;
}