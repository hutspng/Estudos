// ============================================================
// VARIÁVEIS EM C++
// ============================================================

#include <array>
#include <iomanip>
#include <iostream>
#include <map>
#include <optional>
#include <string>
#include <tuple>
#include <utility>
#include <variant>
#include <vector>

// ------------------------------------------------------------
// 0. ESCOPO GLOBAL E VÍNCULO EXTERNO/INTERNO
// ------------------------------------------------------------
// Variável global: duração de armazenamento estática.
int contador_global = 0;

// const global em namespace global tende a ter linkage interno.
const int LIMITE_INTERNO = 100;

// inline constexpr evita múltiplas definições em headers (C++17+).
inline constexpr double PI = 3.141592653589793;

void exemplo_escopo_e_lifetime() {
	// ------------------------------------------------------------
	// 1. DECLARAÇÃO E INICIALIZAÇÃO
	// ------------------------------------------------------------
	// C++ separa declaração (tipo + nome) de inicialização (valor inicial).
	int idade;               // declarado, NÃO inicializado (valor indefinido)
	idade = 15;              // atribuição posterior

	int ano = 2026;          // copy initialization
	int mes(3);              // direct initialization
	int dia{15};             // list initialization (uniform initialization)

	// Evita narrowing conversion:
	// int erro{3.14};       // ERRO de compilação

	std::cout << "Idade: " << idade << "\n";
	std::cout << "Data: " << dia << "/" << mes << "/" << ano << "\n";

	// ------------------------------------------------------------
	// 2. TIPOS FUNDAMENTAIS E MODIFICADORES
	// ------------------------------------------------------------
	bool ativo = true;
	char letra = 'C';
	signed char pequeno = -10;
	unsigned char byte = 255;

	short s = -32000;
	unsigned short us = 65000;
	int inteiro = 42;
	unsigned int uinteiro = 42u;
	long longo = 1000000L;
	long long muito_longo = 9000000000LL;

	float f = 3.14f;
	double d = 3.1415926535;
	long double ld = 2.718281828459045L;

	std::cout << "ativo=" << std::boolalpha << ativo << ", letra=" << letra << "\n";
	std::cout << "int=" << inteiro << ", unsigned int=" << uinteiro << "\n";
	std::cout << "float=" << f << ", double=" << d << ", long double=" << ld << "\n";

	// ------------------------------------------------------------
	// 3. INFERÊNCIA DE TIPO COM auto
	// ------------------------------------------------------------
	auto nome = std::string{"C++"};
	auto versao = 23;              // int
	auto taxa = 0.5;               // double

	std::cout << "nome=" << nome << ", versao=" << versao << ", taxa=" << taxa << "\n";

	// auto com brace initialization pode deduzir initializer_list em alguns casos.
	auto valor1 = 10;    // int
	auto valor2{10};     // int (C++17+)
	std::cout << "valor1=" << valor1 << ", valor2=" << valor2 << "\n";

	// ------------------------------------------------------------
	// 4. CONST, constexpr E constinit
	// ------------------------------------------------------------
	const int max_tentativas = 3;               // imutável em runtime
	constexpr int buffer_base = 8 * 1024;       // constante em compile-time
	constinit static int cache = 1;             // inicialização estática garantida

	++cache;
	std::cout << "max_tentativas=" << max_tentativas
			  << ", buffer_base=" << buffer_base
			  << ", cache=" << cache << "\n";

	// ------------------------------------------------------------
	// 5. REFERÊNCIAS (&) E REFERÊNCIAS CONST
	// ------------------------------------------------------------
	int x = 10;
	int& ref = x;                // alias de x
	const int& cref = x;         // referência somente leitura

	ref = 20;                    // altera x
	std::cout << "x=" << x << ", ref=" << ref << ", cref=" << cref << "\n";

	// const ref pode se ligar a temporários:
	const int& temporario = 100 + 23;
	std::cout << "temporario=" << temporario << "\n";

	// ------------------------------------------------------------
	// 6. PONTEIROS (*) E NULIDADE
	// ------------------------------------------------------------
	int numero = 7;
	int* ptr = &numero;
	int* nulo = nullptr;

	std::cout << "numero=" << numero << ", *ptr=" << *ptr << "\n";
	std::cout << "nulo é nullptr? " << std::boolalpha << (nulo == nullptr) << "\n";

	*ptr = 9; // altera numero indiretamente
	std::cout << "numero após *ptr = 9 -> " << numero << "\n";

	// ------------------------------------------------------------
	// 7. SEMÂNTICA DE VALOR, CÓPIA E MOVE
	// ------------------------------------------------------------
	std::string original = "texto grande";
	std::string copia = original;             // cópia
	std::string movido = std::move(original); // move (original fica válido, mas estado não especificado)

	std::cout << "copia=" << copia << ", movido=" << movido
			  << ", original(pos-move)='" << original << "'\n";

	// ------------------------------------------------------------
	// 8. ESCOPO LÉXICO E SOMBREAMENTO (SHADOWING)
	// ------------------------------------------------------------
	int valor = 10;
	std::cout << "valor externo=" << valor << "\n";

	{
		int valor = 99; // sombreia o valor externo dentro deste bloco
		std::cout << "valor interno=" << valor << "\n";
	}

	std::cout << "valor externo após bloco=" << valor << "\n";

	// ------------------------------------------------------------
	// 9. DURAÇÃO DE ARMAZENAMENTO
	// ------------------------------------------------------------
	// automática: variável local comum
	int automatico = 1;

	// estática local: inicializa 1x e preserva valor entre chamadas
	static int contador_chamadas = 0;
	++contador_chamadas;

	std::cout << "automatico=" << automatico
			  << ", contador_chamadas=" << contador_chamadas << "\n";
}

void exemplo_static_local() {
	static int contador = 0;
	++contador;
	std::cout << "exemplo_static_local() -> contador=" << contador << "\n";
}

int main() {
	// ------------------------------------------------------------
	// 10. DADOS COMPOSTOS EM VARIÁVEIS
	// ------------------------------------------------------------
	std::string texto = "Olá, C++";
	std::array<int, 3> arr = {1, 2, 3};
	std::vector<int> lista = {10, 20, 30};
	std::tuple<int, std::string> tupla = {1, "item"};
	std::map<std::string, int> mapa = {{"a", 1}, {"b", 2}};

	std::cout << "texto=" << texto << "\n";
	std::cout << "arr[0]=" << arr[0] << ", lista[1]=" << lista[1] << "\n";
	std::cout << "tupla=(" << std::get<0>(tupla) << ", " << std::get<1>(tupla) << ")\n";
	std::cout << "mapa['b']=" << mapa["b"] << "\n";

	// ------------------------------------------------------------
	// 11. OPTIONAL E VARIANT
	// ------------------------------------------------------------
	std::optional<int> talvez_idade;
	std::optional<int> idade_definida = 30;

	if (!talvez_idade) {
		std::cout << "talvez_idade está vazio\n";
	}
	if (idade_definida.has_value()) {
		std::cout << "idade_definida=" << *idade_definida << "\n";
	}

	std::variant<int, std::string> dado = 42;
	std::cout << "variant int=" << std::get<int>(dado) << "\n";
	dado = std::string{"quarenta e dois"};
	std::cout << "variant string=" << std::get<std::string>(dado) << "\n";

	// ------------------------------------------------------------
	// 12. DESESTRUTURAÇÃO COM STRUCTURED BINDINGS (C++17)
	// ------------------------------------------------------------
	auto [codigo, descricao] = std::pair<int, std::string>{200, "OK"};
	std::cout << "codigo=" << codigo << ", descricao=" << descricao << "\n";

	auto [k, v] = *mapa.begin();
	std::cout << "primeiro item do mapa: " << k << "=" << v << "\n";

	// ------------------------------------------------------------
	// 13. CONVERSÕES DE TIPO
	// ------------------------------------------------------------
	double preco = 19.99;
	int preco_inteiro = static_cast<int>(preco); // conversão explícita e segura

	std::cout << "preco=" << preco << ", preco_inteiro=" << preco_inteiro << "\n";

	// ------------------------------------------------------------
	// 14. CUIDADOS IMPORTANTES COM VARIÁVEIS
	// ------------------------------------------------------------
	// (a) Variável local sem inicialização -> valor indefinido.
	int inicializada = 0;
	std::cout << "inicializada=" << inicializada << "\n";

	// (b) Overflow de inteiros assinados é comportamento indefinido.
	// (c) Acesso fora dos limites de array/vector é erro grave.
	// (d) Ponteiro dangling (apontando para objeto destruído) é perigoso.
	// (e) Prefira inicializar sempre e usar tipos corretos.

	// ------------------------------------------------------------
	// 15. ESCOPO, LIFETIME E STATIC EM AÇÃO
	// ------------------------------------------------------------
	exemplo_escopo_e_lifetime();
	exemplo_static_local();
	exemplo_static_local();

	// ------------------------------------------------------------
	// 16. GLOBAIS E CONSTANTES GLOBAIS
	// ------------------------------------------------------------
	++contador_global;
	std::cout << "contador_global=" << contador_global
			  << ", LIMITE_INTERNO=" << LIMITE_INTERNO
			  << ", PI=" << PI << "\n";

	// ------------------------------------------------------------
	// 17. RESUMO RÁPIDO
	// ------------------------------------------------------------
	std::cout << "Resumo: em C++, variáveis têm tipo, escopo, duração e regras de inicialização.\n";
	std::cout << "Use inicialização explícita, const/constexpr quando possível e atenção a ponteiros.\n";

	return 0;
}

