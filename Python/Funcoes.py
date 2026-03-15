# ============================================================
# FUNÇÕES EM PYTHON
# ============================================================

# ------------------------------------------------------------
# 1. O QUE É UMA FUNÇÃO
# ------------------------------------------------------------
# Função é um bloco reutilizável de código que executa uma tarefa.
# Ela pode receber entradas (parâmetros) e devolver uma saída (return).


def saudacao_basica():
	print("Olá! Esta é uma função básica.")


saudacao_basica()


# ------------------------------------------------------------
# 2. DEFININDO E CHAMANDO FUNÇÕES
# ------------------------------------------------------------
# Usamos a palavra-chave def para definir uma função.


def exibir_nome(nome):
	print(f"Nome recebido: {nome}")


exibir_nome("Ana")


# ------------------------------------------------------------
# 3. PARÂMETROS E ARGUMENTOS
# ------------------------------------------------------------
# Parâmetro: nome definido na função.
# Argumento: valor real enviado na chamada.


def somar(a, b):
	print(f"Soma: {a + b}")


somar(10, 5)


# ------------------------------------------------------------
# 4. RETURN (RETORNO DE VALOR)
# ------------------------------------------------------------
# return encerra a função e devolve um valor para quem chamou.


def multiplicar(a, b):
	resultado = a * b
	return resultado


produto = multiplicar(4, 3)
print(f"Produto: {produto}")


# ------------------------------------------------------------
# 5. RETURN IMPLÍCITO (None)
# ------------------------------------------------------------
# Se uma função não usar return, o valor retornado é None.


def funcao_sem_retorno():
	print("Executa algo, mas não retorna valor explícito.")


valor = funcao_sem_retorno()
print(f"Retorno de funcao_sem_retorno: {valor}")


# ------------------------------------------------------------
# 6. PARÂMETROS COM VALOR PADRÃO
# ------------------------------------------------------------
# Podemos definir valores padrão para parâmetros opcionais.


def saudacao(nome, mensagem="Bem-vindo"):
	print(f"{mensagem}, {nome}!")


saudacao("Carlos")
saudacao("Maria", "Olá")


# ------------------------------------------------------------
# 7. ARGUMENTOS NOMEADOS (KEYWORD ARGUMENTS)
# ------------------------------------------------------------
# Podemos informar argumentos pelo nome, sem depender da ordem.


def cadastrar_usuario(nome, idade, cidade):
	print(f"Usuário: {nome}, {idade} anos, cidade: {cidade}")


cadastrar_usuario(cidade="Recife", nome="João", idade=28)


# ------------------------------------------------------------
# 8. ARGUMENTOS POSICIONAIS E NOMEADOS
# ------------------------------------------------------------
# Regra: posicionais primeiro, nomeados depois.


def exemplo_ordem(a, b, c):
	print(f"a={a}, b={b}, c={c}")


exemplo_ordem(1, c=3, b=2)


# ------------------------------------------------------------
# 9. *args (QUANTIDADE VARIÁVEL DE ARGUMENTOS POSICIONAIS)
# ------------------------------------------------------------
# *args reúne argumentos extras em uma tupla.


def somar_varios(*args):
	total = sum(args)
	print(f"Soma de {args} = {total}")


somar_varios(1, 2, 3)
somar_varios(10, 20, 30, 40)


# ------------------------------------------------------------
# 10. **kwargs (QUANTIDADE VARIÁVEL DE ARGUMENTOS NOMEADOS)
# ------------------------------------------------------------
# **kwargs reúne argumentos nomeados extras em um dicionário.


def exibir_dados(**kwargs):
	print(f"Dados recebidos: {kwargs}")


exibir_dados(nome="Lia", idade=22, curso="Python")


# ------------------------------------------------------------
# 11. COMBINANDO TIPOS DE PARÂMETRO
# ------------------------------------------------------------
# Ordem recomendada:
# 1) posicionais obrigatórios
# 2) *args
# 3) parâmetros somente nomeados
# 4) **kwargs


def exemplo_completo(a, b, *args, opcao=True, **kwargs):
	print(f"a={a}, b={b}, args={args}, opcao={opcao}, kwargs={kwargs}")


exemplo_completo(1, 2, 3, 4, 5, opcao=False, modo="teste", nivel=2)


# ------------------------------------------------------------
# 12. PARÂMETROS SOMENTE POSICIONAIS (/)
# ------------------------------------------------------------
# A partir do /, os parâmetros à esquerda são somente posicionais.


def dividir(a, b, /):
	return a / b


print(f"dividir(10, 2) = {dividir(10, 2)}")


# ------------------------------------------------------------
# 13. PARÂMETROS SOMENTE NOMEADOS (*)
# ------------------------------------------------------------
# Após *, todos os parâmetros devem ser passados por nome.


def criar_conta(nome, *, plano="básico", ativo=True):
	print(f"Conta: nome={nome}, plano={plano}, ativo={ativo}")


criar_conta("Marcos", plano="premium", ativo=False)


# ------------------------------------------------------------
# 14. DESEMPACOTAMENTO NA CHAMADA
# ------------------------------------------------------------
# Podemos desempacotar lista/tupla com * e dicionário com **.


def apresentar(nome, idade, cidade):
	print(f"{nome}, {idade} anos, {cidade}")


dados_lista = ["Aline", 26, "Fortaleza"]
apresentar(*dados_lista)

dados_dict = {"nome": "Bruno", "idade": 31, "cidade": "Curitiba"}
apresentar(**dados_dict)


# ------------------------------------------------------------
# 15. ESCOPO DE VARIÁVEIS (LEGB)
# ------------------------------------------------------------
# LEGB: Local, Enclosing, Global, Built-in.

variavel_global = "GLOBAL"


def exemplo_escopo():
	variavel_local = "LOCAL"
	print(f"Dentro da função -> {variavel_local}")
	print(f"Acessando global -> {variavel_global}")


exemplo_escopo()


# ------------------------------------------------------------
# 16. PALAVRA-CHAVE global
# ------------------------------------------------------------
# Permite alterar variável global dentro da função.

contador = 0


def incrementar_contador():
	global contador
	contador += 1


incrementar_contador()
incrementar_contador()
print(f"contador global = {contador}")


# ------------------------------------------------------------
# 17. PALAVRA-CHAVE nonlocal
# ------------------------------------------------------------
# Usada para alterar variável do escopo externo imediato (enclosing).


def funcao_externa():
	total = 0

	def funcao_interna():
		nonlocal total
		total += 1
		print(f"total interno = {total}")

	funcao_interna()
	funcao_interna()
	print(f"total final na externa = {total}")


funcao_externa()


# ------------------------------------------------------------
# 18. DOCSTRINGS
# ------------------------------------------------------------
# Docstring é a documentação interna da função.


def calcular_media(n1, n2):
	"""Retorna a média aritmética entre dois números."""
	return (n1 + n2) / 2


print(f"Média: {calcular_media(8, 6)}")
print(f"Docstring de calcular_media: {calcular_media.__doc__}")


# ------------------------------------------------------------
# 19. TYPE HINTS (ANOTAÇÕES DE TIPO)
# ------------------------------------------------------------
# Melhoram a leitura e ajudam ferramentas de análise estática.


def subtrair(a: float, b: float) -> float:
	return a - b


print(f"Subtração: {subtrair(10.0, 3.5)}")


# ------------------------------------------------------------
# 20. FUNÇÕES COMO OBJETOS (FIRST-CLASS)
# ------------------------------------------------------------
# Funções podem ser atribuídas, passadas como argumento e retornadas.


def dobrar(x):
	return x * 2


operacao = dobrar
print(f"operacao(7) = {operacao(7)}")


def aplicar_funcao(valor, funcao):
	return funcao(valor)


print(f"aplicar_funcao(5, dobrar) = {aplicar_funcao(5, dobrar)}")


# ------------------------------------------------------------
# 21. FUNÇÕES LAMBDA
# ------------------------------------------------------------
# Lambda cria função pequena e anônima em uma linha.

triplo = lambda x: x * 3
print(f"triplo(4) = {triplo(4)}")


# ------------------------------------------------------------
# 22. map, filter e sorted COM FUNÇÕES
# ------------------------------------------------------------

numeros = [1, 2, 3, 4, 5, 6]

quadrados = list(map(lambda x: x**2, numeros))
pares = list(filter(lambda x: x % 2 == 0, numeros))
ordenado_por_ultimo_digito = sorted([21, 14, 35, 42], key=lambda x: x % 10)

print(f"quadrados: {quadrados}")
print(f"pares: {pares}")
print(f"ordenado por último dígito: {ordenado_por_ultimo_digito}")


# ------------------------------------------------------------
# 23. CLOSURES
# ------------------------------------------------------------
# Closure ocorre quando função interna "lembra" variáveis do escopo externo.


def criar_multiplicador(fator):
	def multiplicar(numero):
		return numero * fator

	return multiplicar


duplicar = criar_multiplicador(2)
triplicar = criar_multiplicador(3)

print(f"duplicar(10) = {duplicar(10)}")
print(f"triplicar(10) = {triplicar(10)}")


# ------------------------------------------------------------
# 24. DECORATORS (DECORADORES)
# ------------------------------------------------------------
# Decorator é função que recebe outra função e devolve uma nova função
# com comportamento adicional.


def meu_decorator(funcao):
	def wrapper(*args, **kwargs):
		print("Antes da função")
		resultado = funcao(*args, **kwargs)
		print("Depois da função")
		return resultado

	return wrapper


@meu_decorator
def dizer_oi(nome):
	print(f"Oi, {nome}!")


dizer_oi("Fernanda")


# ------------------------------------------------------------
# 25. RECURSÃO
# ------------------------------------------------------------
# Recursão: função chamando ela mesma.
# Sempre precisa de condição de parada.


def fatorial(n):
	if n == 0:
		return 1
	return n * fatorial(n - 1)


print(f"fatorial(5) = {fatorial(5)}")


# ------------------------------------------------------------
# 26. GERADORES (yield)
# ------------------------------------------------------------
# Função com yield gera valores sob demanda.
# Útil para economizar memória em sequências grandes.


def contar_ate(limite):
	atual = 1
	while atual <= limite:
		yield atual
		atual += 1


for numero in contar_ate(5):
	print(f"gerador -> {numero}")


# ------------------------------------------------------------
# 27. FUNÇÕES ASSÍNCRONAS (async/await)
# ------------------------------------------------------------
# async def define coroutine.
# await espera operações assíncronas.
# Exemplo comentado para não exigir execução assíncrona neste arquivo.

# import asyncio
#
# async def tarefa_assincrona():
#     await asyncio.sleep(1)
#     return "concluído"
#
# async def main():
#     resultado = await tarefa_assincrona()
#     print(resultado)
#
# asyncio.run(main())


# ------------------------------------------------------------
# 28. TRATAMENTO DE ERROS EM FUNÇÕES
# ------------------------------------------------------------
# Use try/except para lidar com falhas previsíveis.


def dividir_seguro(a, b):
	try:
		return a / b
	except ZeroDivisionError:
		return "Erro: divisão por zero"


print(f"dividir_seguro(10, 2) = {dividir_seguro(10, 2)}")
print(f"dividir_seguro(10, 0) = {dividir_seguro(10, 0)}")


# ------------------------------------------------------------
# 29. FUNÇÕES EMBUTIDAS ÚTEIS
# ------------------------------------------------------------
# Python possui várias funções prontas: len, sum, min, max, abs, round...

valores = [3, 7, 2, 9]
print(f"len(valores) = {len(valores)}")
print(f"sum(valores) = {sum(valores)}")
print(f"min(valores) = {min(valores)}")
print(f"max(valores) = {max(valores)}")
print(f"abs(-15) = {abs(-15)}")
print(f"round(3.14159, 2) = {round(3.14159, 2)}")


# ------------------------------------------------------------
# 30. BOAS PRÁTICAS COM FUNÇÕES
# ------------------------------------------------------------
# - Dê nomes claros e descritivos.
# - Faça funções curtas e com responsabilidade única.
# - Evite efeitos colaterais desnecessários.
# - Prefira return a depender só de print.
# - Documente com docstring quando necessário.
# - Use type hints para clareza.

print("Boas práticas aplicadas neste arquivo.")


# ------------------------------------------------------------
# 31. BLOCO PRINCIPAL (__name__ == '__main__')
# ------------------------------------------------------------
# Em módulos reais, usamos este bloco para executar testes locais.
# Aqui está só como exemplo comentado.

# if __name__ == "__main__":
#     print("Executando diretamente este arquivo")
