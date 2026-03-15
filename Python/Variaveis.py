# ============================================================
# VARIÁVEIS EM PYTHON
# ============================================================

# ------------------------------------------------------------
# 1. DECLARAÇÃO E ATRIBUIÇÃO
# ------------------------------------------------------------
# Em Python, criamos variáveis ao atribuir um valor com =.
# Não é necessário declarar o tipo antes.

nome = "Python"
idade = 34
versao = 3.12
ativo = True

print(f"Nome: {nome}")
print(f"Idade: {idade}")
print(f"Versão: {versao}")
print(f"Ativo: {ativo}")


# ------------------------------------------------------------
# 2. REATRIBUIÇÃO (RE-BINDING)
# ------------------------------------------------------------
# Python permite reatribuir a variável para outro valor.
# O nome continua o mesmo, mas pode apontar para outro objeto.

x = 10
print(f"x = {x}")

x = 20
print(f"x reatribuído = {x}")

x = x + 5
print(f"x + 5 = {x}")


# ------------------------------------------------------------
# 3. ATRIBUIÇÃO MÚLTIPLA E DESEMPACOTAMENTO
# ------------------------------------------------------------
# Podemos atribuir vários valores de uma vez.

a, b, c = 1, 2, 3
print(f"a={a}, b={b}, c={c}")

# Também podemos usar o mesmo valor para várias variáveis.
d = e = f = 0
print(f"d={d}, e={e}, f={f}")

# Troca de valores sem variável auxiliar.
p, q = 10, 99
p, q = q, p
print(f"p={p}, q={q}")


# ------------------------------------------------------------
# 4. TIPAGEM DINÂMICA
# ------------------------------------------------------------
# Em Python, o tipo pertence ao valor, não ao nome da variável.
# A mesma variável pode receber tipos diferentes ao longo do código.

valor = 42
print(f"valor={valor} ({type(valor).__name__})")

valor = "quarenta e dois"
print(f"valor={valor} ({type(valor).__name__})")


# ------------------------------------------------------------
# 5. TIPOS COMUNS EM VARIÁVEIS
# ------------------------------------------------------------

inteiro = 42
flutuante = 3.14
booleano = False
texto = "olá"
lista = [1, 2, 3]
tupla = (1, 2, 3)
conjunto = {1, 2, 3}
dicionario = {"a": 1, "b": 2}
nulo = None

print(f"inteiro    : {inteiro}")
print(f"flutuante  : {flutuante}")
print(f"booleano   : {booleano}")
print(f"texto      : {texto}")
print(f"lista      : {lista}")
print(f"tupla      : {tupla}")
print(f"conjunto   : {conjunto}")
print(f"dicionario : {dicionario}")
print(f"nulo       : {nulo}")


# ------------------------------------------------------------
# 6. CONVERSÃO DE TIPOS (CASTING)
# ------------------------------------------------------------
# input() retorna string, então muitas vezes convertimos.

numero_texto = "123"
numero_inteiro = int(numero_texto)
numero_real = float("10.5")
numero_para_texto = str(999)

print(f"int('123') -> {numero_inteiro} ({type(numero_inteiro).__name__})")
print(f"float('10.5') -> {numero_real} ({type(numero_real).__name__})")
print(f"str(999) -> {numero_para_texto} ({type(numero_para_texto).__name__})")


# ------------------------------------------------------------
# 7. REGRAS DE NOMENCLATURA
# ------------------------------------------------------------
# - Podem ter letras, números e _
# - Não podem começar com número
# - Não podem usar palavras reservadas (if, for, class, ...)
# - Convenção: snake_case

nome_completo = "Maria Silva"
_interna = "variável válida"
valor2 = 10

print(nome_completo)
print(_interna)
print(valor2)


# ------------------------------------------------------------
# 8. ESCOPO DE VARIÁVEIS (LOCAL E GLOBAL)
# ------------------------------------------------------------
# Variável global existe fora de funções.
# Variável local existe apenas dentro da função.

contador_global = 0


def incrementar_local(valor):
    contador_local = valor + 1
    return contador_local


def incrementar_global():
    global contador_global
    contador_global += 1


print(f"incrementar_local(10) -> {incrementar_local(10)}")
print(f"contador_global antes -> {contador_global}")
incrementar_global()
print(f"contador_global depois -> {contador_global}")


# ------------------------------------------------------------
# 9. IDENTIDADE (is) X IGUALDADE (==)
# ------------------------------------------------------------
# == compara conteúdo.
# is compara se é o mesmo objeto na memória.

obj1 = [1, 2]
obj2 = [1, 2]
obj3 = obj1

print(f"obj1 == obj2: {obj1 == obj2}")
print(f"obj1 is obj2: {obj1 is obj2}")
print(f"obj1 is obj3: {obj1 is obj3}")


# ------------------------------------------------------------
# 10. MUTABILIDADE E REFERÊNCIAS
# ------------------------------------------------------------
# Listas e dicionários são mutáveis.
# Se duas variáveis apontam para a mesma lista, mudar em uma afeta a outra.

lista_a = [1, 2, 3]
lista_b = lista_a
lista_b.append(4)

print(f"lista_a após append em lista_b: {lista_a}")
print(f"lista_b após append: {lista_b}")

# Para evitar isso, faça cópia.
lista_c = [1, 2, 3]
lista_d = lista_c.copy()
lista_d.append(4)

print(f"lista_c (original): {lista_c}")
print(f"lista_d (cópia alterada): {lista_d}")


# ------------------------------------------------------------
# 11. CONSTANTES (CONVENÇÃO)
# ------------------------------------------------------------
# Python não tem constante "real" por linguagem.
# A convenção é usar nome em MAIÚSCULAS para indicar que não deve mudar.

PI = 3.14159
TAXA_JUROS_MENSAL = 0.015

print(f"PI = {PI}")
print(f"TAXA_JUROS_MENSAL = {TAXA_JUROS_MENSAL}")


# ------------------------------------------------------------
# 12. ANOTAÇÕES DE TIPO (TYPE HINTS)
# ------------------------------------------------------------
# Type hints ajudam IDEs, linters e leitura do código.
# Não impedem reatribuição em tempo de execução por padrão.

usuario: str = "joao"
pontos: int = 100
saldo: float = 250.75

print(f"usuario={usuario}, pontos={pontos}, saldo={saldo}")


# ------------------------------------------------------------
# 13. EXEMPLO COM input() (COMENTADO PARA NÃO BLOQUEAR EXECUÇÃO)
# ------------------------------------------------------------
# Descomente se quiser testar interação no terminal.

# nome_usuario = input("Digite seu nome: ")
# idade_usuario = int(input("Digite sua idade: "))
# print(f"Olá, {nome_usuario}! Você tem {idade_usuario} anos.")


# ------------------------------------------------------------
# 14. BOAS PRÁTICAS
# ------------------------------------------------------------
# - Use nomes claros e descritivos.
# - Evite sobrescrever built-ins: list, str, dict, etc.
# - Mantenha variáveis no menor escopo possível.
# - Prefira código legível a abreviações excessivas.

print("Boas práticas aplicadas neste arquivo.")
