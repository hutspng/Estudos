// ============================================================
// FUNÇÕES EM C++
// ============================================================

#include <algorithm>
#include <cmath>
#include <functional>
#include <initializer_list>
#include <iostream>
#include <numeric>
#include <optional>
#include <string>
#include <utility>
#include <vector>

// ------------------------------------------------------------
// 1. DECLARAÇÃO, DEFINIÇÃO E CHAMADA
// ------------------------------------------------------------
// Declaração (protótipo): informa assinatura antes do uso.
int somar(int a, int b);

// Definição: implementação da função.
int somar(int a, int b) {
	return a + b;
}

// ------------------------------------------------------------
// 2. PARÂMETROS POR VALOR, REFERÊNCIA E REFERÊNCIA CONST
// ------------------------------------------------------------
void incrementar_por_valor(int n) {
	++n;
	std::cout << "dentro de incrementar_por_valor: " << n << "\n";
}

void incrementar_por_referencia(int& n) {
	++n;
}

int tamanho_texto(const std::string& texto) {
	return static_cast<int>(texto.size());
}

// ------------------------------------------------------------
// 3. PARÂMETROS COM VALOR PADRÃO
// ------------------------------------------------------------
std::string montar_url(const std::string& host, int porta = 443, const std::string& protocolo = "https") {
	return protocolo + "://" + host + ":" + std::to_string(porta);
}

// ------------------------------------------------------------
// 4. SOBRECARGA (OVERLOAD)
// ------------------------------------------------------------
int area(int lado) {
	return lado * lado;
}

int area(int largura, int altura) {
	return largura * altura;
}

double area(double raio) {
	return 3.141592653589793 * raio * raio;
}

// ------------------------------------------------------------
// 5. FUNÇÕES INLINE
// ------------------------------------------------------------
inline int quadrado(int x) {
	return x * x;
}

// ------------------------------------------------------------
// 6. FUNÇÕES COM auto (C++14+) E TIPO DE RETORNO TRAILING
// ------------------------------------------------------------
auto multiplicar(int a, int b) -> int {
	return a * b;
}

// ------------------------------------------------------------
// 7. RECURSÃO
// ------------------------------------------------------------
long long fatorial(int n) {
	if (n <= 1) {
		return 1;
	}
	return n * fatorial(n - 1);
}

int fibonacci(int n) {
	if (n <= 1) {
		return n;
	}
	return fibonacci(n - 1) + fibonacci(n - 2);
}

// ------------------------------------------------------------
// 8. RECURSÃO EM CAUDA (ESTILO) COM ACUMULADOR
// ------------------------------------------------------------
long long soma_ate_tail(int n, long long acumulador = 0) {
	if (n <= 0) {
		return acumulador;
	}
	return soma_ate_tail(n - 1, acumulador + n);
}

// ------------------------------------------------------------
// 9. FUNÇÕES constexpr / consteval / constinit (contexto)
// ------------------------------------------------------------
constexpr int potencia2(int x) {
	return x * x;
}

consteval int dobro_em_compile_time(int x) {
	return x * 2;
}

constinit int contador_estatico_inicializado = 10;

// ------------------------------------------------------------
// 10. SOBRECARGA COM REFERÊNCIAS LVALUE/RVALUE
// ------------------------------------------------------------
void processar(const std::string& valor) {
	std::cout << "processar lvalue/const ref: " << valor << "\n";
}

void processar(std::string&& valor) {
	std::cout << "processar rvalue ref: " << valor << "\n";
}

// ------------------------------------------------------------
// 11. FUNÇÕES COM EXCEÇÕES
// ------------------------------------------------------------
double dividir(double a, double b) {
	if (b == 0.0) {
		throw std::runtime_error("divisão por zero");
	}
	return a / b;
}

// ------------------------------------------------------------
// 12. FUNÇÕES QUE RETORNAM VÁRIOS VALORES
// ------------------------------------------------------------
std::pair<int, int> quociente_resto(int a, int b) {
	return {a / b, a % b};
}

std::optional<double> raiz_quadrada_se_valida(double valor) {
	if (valor < 0.0) {
		return std::nullopt;
	}
	return std::sqrt(valor);
}

// ------------------------------------------------------------
// 13. FUNÇÕES VARIÁDICAS MODERNAS (TEMPLATES)
// ------------------------------------------------------------
template <typename... Ts>
auto soma_variadica(Ts... valores) {
	return (valores + ... + 0);
}

// ------------------------------------------------------------
// 14. TEMPLATES DE FUNÇÃO
// ------------------------------------------------------------
template <typename T>
T maximo(T a, T b) {
	return (a > b) ? a : b;
}

template <typename T>
T media(std::initializer_list<T> valores) {
	T total = std::accumulate(valores.begin(), valores.end(), T{});
	return total / static_cast<T>(valores.size());
}

// ------------------------------------------------------------
// 15. ESPECIALIZAÇÃO DE TEMPLATE
// ------------------------------------------------------------
template <typename T>
bool iguais(T a, T b) {
	return a == b;
}

template <>
bool iguais<double>(double a, double b) {
	return std::fabs(a - b) < 1e-9;
}

// ------------------------------------------------------------
// 16. LAMBDAS (FUNÇÕES ANÔNIMAS)
// ------------------------------------------------------------
void exemplo_lambdas() {
	auto dobro = [](int x) { return x * 2; };
	std::cout << "dobro(8)=" << dobro(8) << "\n";

	int fator = 3;
	auto triplicar = [fator](int x) { return x * fator; }; // captura por valor
	std::cout << "triplicar(5)=" << triplicar(5) << "\n";

	int contador = 0;
	auto contar = [&contador]() { ++contador; }; // captura por referência
	contar();
	contar();
	std::cout << "contador capturado por referência=" << contador << "\n";

	std::vector<int> numeros = {1, 2, 3, 4, 5, 6};
	int pares = std::count_if(numeros.begin(), numeros.end(), [](int x) { return x % 2 == 0; });
	std::cout << "quantidade de pares=" << pares << "\n";
}

// ------------------------------------------------------------
// 17. PONTEIROS PARA FUNÇÃO E CALLBACKS
// ------------------------------------------------------------
int aplicar_operacao(int a, int b, int (*op)(int, int)) {
	return op(a, b);
}

int subtrair(int a, int b) {
	return a - b;
}

// ------------------------------------------------------------
// 18. std::function (CALLABLES GENÉRICOS)
// ------------------------------------------------------------
int executar_callback(int valor, const std::function<int(int)>& callback) {
	return callback(valor);
}

// ------------------------------------------------------------
// 19. FUNÇÕES-MEMBRO ESTÁTICAS EM CLASSE
// ------------------------------------------------------------
class Conversor {
public:
	static double celsius_para_fahrenheit(double c) {
		return c * 1.8 + 32.0;
	}
};

// ------------------------------------------------------------
// 20. QUALIFICADORES: [[nodiscard]] E noexcept
// ------------------------------------------------------------
[[nodiscard]] int buscar_indice(const std::vector<int>& dados, int alvo) {
	for (std::size_t i = 0; i < dados.size(); ++i) {
		if (dados[i] == alvo) {
			return static_cast<int>(i);
		}
	}
	return -1;
}

int tamanho_vetor(const std::vector<int>& dados) noexcept {
	return static_cast<int>(dados.size());
}

// ------------------------------------------------------------
// 21. FUNÇÕES DE MESMO NOME EM NAMESPACES
// ------------------------------------------------------------
namespace texto {
std::string formatar(const std::string& valor) {
	return "[texto] " + valor;
}
}

namespace numero {
std::string formatar(int valor) {
	return "[numero] " + std::to_string(valor);
}
}

// ------------------------------------------------------------
// 22. FORWARDING REFERENCE E std::forward
// ------------------------------------------------------------
void receber_valor(const std::string& s) {
	std::cout << "receber_valor const&: " << s << "\n";
}

void receber_valor(std::string&& s) {
	std::cout << "receber_valor &&: " << s << "\n";
}

template <typename T>
void encaminhar(T&& valor) {
	receber_valor(std::forward<T>(valor));
}

// ------------------------------------------------------------
// 23. FUNÇÕES E ALGORITMOS DA STL
// ------------------------------------------------------------
void exemplo_algoritmos() {
	std::vector<int> valores = {1, 2, 3, 4, 5};

	std::transform(valores.begin(), valores.end(), valores.begin(), [](int x) { return x * x; });
	std::cout << "quadrados: ";
	for (int v : valores) {
		std::cout << v << " ";
	}
	std::cout << "\n";

	int soma = std::accumulate(valores.begin(), valores.end(), 0);
	std::cout << "soma dos quadrados=" << soma << "\n";
}

// ------------------------------------------------------------
// 24. CUIDADOS IMPORTANTES COM FUNÇÕES
// ------------------------------------------------------------
// (a) Evite retorno de referência para variáveis locais.
// (b) Use const ref para evitar cópias caras quando não precisa modificar.
// (c) Prefira templates e sobrecarga com clareza, sem ambiguidades.
// (d) Marque noexcept quando apropriado.
// (e) Prefira lambda para callbacks locais curtos.

int main() {
	// ------------------------------------------------------------
	// DEMONSTRAÇÕES
	// ------------------------------------------------------------
	std::cout << "somar(3,4)=" << somar(3, 4) << "\n";

	int n = 10;
	incrementar_por_valor(n);
	std::cout << "fora de incrementar_por_valor: " << n << "\n";
	incrementar_por_referencia(n);
	std::cout << "fora de incrementar_por_referencia: " << n << "\n";

	std::cout << "tamanho_texto('C++')=" << tamanho_texto("C++") << "\n";
	std::cout << "URL padrão: " << montar_url("localhost") << "\n";
	std::cout << "URL custom: " << montar_url("localhost", 8080, "http") << "\n";

	std::cout << "area quadrado(5)=" << area(5) << "\n";
	std::cout << "area retângulo(4,6)=" << area(4, 6) << "\n";
	std::cout << "area círculo(2.5)=" << area(2.5) << "\n";

	std::cout << "quadrado(9)=" << quadrado(9) << "\n";
	std::cout << "multiplicar(6,7)=" << multiplicar(6, 7) << "\n";

	std::cout << "fatorial(6)=" << fatorial(6) << "\n";
	std::cout << "fibonacci(10)=" << fibonacci(10) << "\n";
	std::cout << "soma_ate_tail(100)=" << soma_ate_tail(100) << "\n";

	constexpr int p = potencia2(12);
	constexpr int d = dobro_em_compile_time(21);
	std::cout << "potencia2(12)=" << p << ", dobro_em_compile_time(21)=" << d << "\n";

	std::string nome = "Ana";
	processar(nome);
	processar(std::string{"João"});

	try {
		std::cout << "dividir(10,2)=" << dividir(10, 2) << "\n";
		std::cout << "dividir(10,0)=" << dividir(10, 0) << "\n";
	} catch (const std::exception& ex) {
		std::cout << "erro capturado: " << ex.what() << "\n";
	}

	auto [q, r] = quociente_resto(17, 5);
	std::cout << "quociente=" << q << ", resto=" << r << "\n";

	auto raiz_ok = raiz_quadrada_se_valida(16.0);
	auto raiz_err = raiz_quadrada_se_valida(-4.0);
	if (raiz_ok) {
		std::cout << "raiz(16)=" << *raiz_ok << "\n";
	}
	if (!raiz_err) {
		std::cout << "raiz(-4): inválida\n";
	}

	std::cout << "soma_variadica(1,2,3,4,5)=" << soma_variadica(1, 2, 3, 4, 5) << "\n";
	std::cout << "maximo(10,20)=" << maximo(10, 20) << "\n";
	std::cout << "media({2.0,4.0,6.0})=" << media<double>({2.0, 4.0, 6.0}) << "\n";
	std::cout << std::boolalpha;
	std::cout << "iguais<double>(0.1+0.2, 0.3)=" << iguais<double>(0.1 + 0.2, 0.3) << "\n";

	exemplo_lambdas();

	std::cout << "aplicar_operacao(somar): " << aplicar_operacao(7, 3, somar) << "\n";
	std::cout << "aplicar_operacao(subtrair): " << aplicar_operacao(7, 3, subtrair) << "\n";

	int resultado_callback = executar_callback(10, [](int x) { return x * x * x; });
	std::cout << "executar_callback(cubo): " << resultado_callback << "\n";

	std::cout << "25C em F = " << Conversor::celsius_para_fahrenheit(25.0) << "\n";

	std::vector<int> dados = {10, 20, 30, 40};
	int indice = buscar_indice(dados, 30);
	std::cout << "indice de 30=" << indice << "\n";
	std::cout << "tamanho_vetor=" << tamanho_vetor(dados) << "\n";

	std::cout << texto::formatar("função") << "\n";
	std::cout << numero::formatar(123) << "\n";

	std::string s = "LValue";
	encaminhar(s);
	encaminhar(std::string{"RValue"});

	exemplo_algoritmos();

	std::cout << "contador_estatico_inicializado=" << contador_estatico_inicializado << "\n";

	std::cout << "Resumo: funções em C++ suportam sobrecarga, templates, lambdas, callbacks e avaliação em compile-time.\n";
	std::cout << "Escolha a assinatura correta (valor/ref/const ref/rvalue) para segurança e performance.\n";

	return 0;
}

