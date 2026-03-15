# ============================================================
# FUNÇÕES EM ELIXIR
# ============================================================

# ------------------------------------------------------------
# 1. FUNÇÕES NOMEADAS (em módulos)
# ------------------------------------------------------------
# Funções nomeadas são definidas com `def` dentro de módulos.
# São identificadas por nome/aridade: ex. somar/2

defmodule Matematica do
  def somar(a, b) do
    a + b
  end

  def subtrair(a, b) do
    a - b
  end
end

IO.puts(Matematica.somar(3, 4))      # 7
IO.puts(Matematica.subtrair(10, 3))  # 7

# ------------------------------------------------------------
# 2. FUNÇÕES PRIVADAS (defp)
# ------------------------------------------------------------
# Acessíveis apenas dentro do próprio módulo.

defmodule Circulo do
  def area(raio), do: :math.pi() * quadrado(raio)

  defp quadrado(n), do: n * n   # privada
end

IO.puts(Circulo.area(5))   # 78.53...
# Circulo.quadrado(5)      # erro: função privada

# ------------------------------------------------------------
# 3. SINTAXE COMPACTA (do:)
# ------------------------------------------------------------
# Para funções de uma linha, use a forma compacta com `do:`.

defmodule Saudacao do
  def ola(nome), do: "Olá, #{nome}!"
  def tchau(nome), do: "Tchau, #{nome}!"
end

IO.puts(Saudacao.ola("Maria"))
IO.puts(Saudacao.tchau("João"))

# ------------------------------------------------------------
# 4. FUNÇÕES ANÔNIMAS
# ------------------------------------------------------------
# Definidas com `fn ... end`. Chamadas com ponto: func.(args).

dobro = fn x -> x * 2 end
IO.puts(dobro.(7))   # 14

# Com múltiplos argumentos
somar = fn a, b -> a + b end
IO.puts(somar.(3, 5))   # 8

# Atribuição imediata e chamada
(fn x -> IO.puts("Valor: #{x}") end).(42)

# ------------------------------------------------------------
# 5. CAPTURA DE FUNÇÕES (&)
# ------------------------------------------------------------
# O operador & captura funções nomeadas ou cria atalhos para anônimas.

# Capturando função nomeada (módulo/aridade)
dobrar = &Matematica.somar/2
IO.puts(dobrar.(4, 4))   # 8

# Atalho para função anônima com &1, &2...
triplo = &(&1 * 3)
IO.puts(triplo.(6))   # 18

quadrado = &(&1 * &1)
IO.puts(quadrado.(5))   # 25

# Capturando funções do Kernel
imprimir = &IO.puts/1
imprimir.("Captura de função!")

# ------------------------------------------------------------
# 6. ARIDADE (ARITY)
# ------------------------------------------------------------
# Aridade é o número de argumentos de uma função.
# Funções com mesmo nome e aridades diferentes são funções DISTINTAS.

defmodule Apresentacao do
  def apresentar(nome), do: "Eu sou #{nome}."
  def apresentar(nome, idade), do: "Eu sou #{nome} e tenho #{idade} anos."
  def apresentar(nome, idade, cidade), do: "Eu sou #{nome}, #{idade} anos, de #{cidade}."
end

IO.puts(Apresentacao.apresentar("Ana"))
IO.puts(Apresentacao.apresentar("Ana", 30))
IO.puts(Apresentacao.apresentar("Ana", 30, "São Paulo"))

# ------------------------------------------------------------
# 7. ARGUMENTOS PADRÃO (DEFAULT ARGUMENTS)
# ------------------------------------------------------------
# Use `\\` para definir valores padrão.

defmodule Conexao do
  def conectar(host, porta \\ 4000, protocolo \\ "https") do
    "#{protocolo}://#{host}:#{porta}"
  end
end

IO.puts(Conexao.conectar("localhost"))
IO.puts(Conexao.conectar("localhost", 8080))
IO.puts(Conexao.conectar("localhost", 8080, "http"))

# ------------------------------------------------------------
# 8. PATTERN MATCHING EM FUNÇÕES
# ------------------------------------------------------------
# Elixir despacha para a cláusula que faz match com os argumentos.
# As cláusulas são testadas de cima para baixo.

defmodule Fatorial do
  def calcular(0), do: 1
  def calcular(n) when n > 0, do: n * calcular(n - 1)
end

IO.puts(Fatorial.calcular(5))   # 120
IO.puts(Fatorial.calcular(0))   # 1

defmodule Forma do
  def area({:circulo, r}), do: :math.pi() * r * r
  def area({:retangulo, l, a}), do: l * a
  def area({:quadrado, l}), do: l * l
end

IO.puts(Forma.area({:circulo, 3}))
IO.puts(Forma.area({:retangulo, 4, 5}))
IO.puts(Forma.area({:quadrado, 6}))

# ------------------------------------------------------------
# 9. GUARDS (GUARDAS) — when
# ------------------------------------------------------------
# Condições adicionais além do pattern matching.
# Expressões permitidas: comparações, is_*, in, not, and, or, etc.

defmodule Classificador do
  def classificar(n) when is_integer(n) and n < 0,  do: "negativo"
  def classificar(0),                                do: "zero"
  def classificar(n) when is_integer(n) and n > 0,  do: "positivo"
  def classificar(_),                                do: "não é inteiro"
end

IO.puts(Classificador.classificar(-5))
IO.puts(Classificador.classificar(0))
IO.puts(Classificador.classificar(7))
IO.puts(Classificador.classificar(3.14))

# ------------------------------------------------------------
# 10. RECURSÃO
# ------------------------------------------------------------
# Elixir não tem loops imperativos; usa recursão e tail calls.

defmodule Lista do
  def soma([]), do: 0
  def soma([h | t]), do: h + soma(t)

  def comprimento([]), do: 0
  def comprimento([_ | t]), do: 1 + comprimento(t)
end

IO.puts(Lista.soma([1, 2, 3, 4, 5]))       # 15
IO.puts(Lista.comprimento([10, 20, 30]))   # 3

# ------------------------------------------------------------
# 11. TAIL CALL OPTIMIZATION (TCO)
# ------------------------------------------------------------
# Elixir otimiza chamadas recursivas em cauda (última operação).
# Use um acumulador para transformar recursão em tail call.

defmodule TailCall do
  # versão com acumulador (tail recursive)
  def fatorial(n), do: fatorial(n, 1)
  defp fatorial(0, acc), do: acc
  defp fatorial(n, acc), do: fatorial(n - 1, n * acc)

  def soma_lista(lista), do: soma_lista(lista, 0)
  defp soma_lista([], acc), do: acc
  defp soma_lista([h | t], acc), do: soma_lista(t, acc + h)
end

IO.puts(TailCall.fatorial(10))            # 3628800
IO.puts(TailCall.soma_lista([1..100 |> Enum.to_list() |> hd()]))

# ------------------------------------------------------------
# 12. FUNÇÕES DE ALTA ORDEM (HIGHER-ORDER FUNCTIONS)
# ------------------------------------------------------------
# Funções que recebem ou retornam outras funções.

defmodule HigherOrder do
  def aplicar(valor, funcao), do: funcao.(valor)
  def aplicar_dois(a, b, funcao), do: funcao.(a, b)
end

IO.puts(HigherOrder.aplicar(5, fn x -> x * x end))         # 25
IO.puts(HigherOrder.aplicar_dois(3, 7, fn a, b -> a + b end)) # 10

# Enum.map, Enum.filter, Enum.reduce usam funções de alta ordem
quadrados = Enum.map([1, 2, 3, 4, 5], fn x -> x * x end)
IO.puts(inspect(quadrados))   # [1, 4, 9, 16, 25]

pares = Enum.filter([1, 2, 3, 4, 5, 6], fn x -> rem(x, 2) == 0 end)
IO.puts(inspect(pares))   # [2, 4, 6]

total = Enum.reduce([1, 2, 3, 4, 5], 0, fn x, acc -> acc + x end)
IO.puts(total)   # 15

# Com captura &
IO.puts(inspect(Enum.map([1, 2, 3], &(&1 * 2))))   # [2, 4, 6]

# ------------------------------------------------------------
# 13. CLOSURES (FECHAMENTOS)
# ------------------------------------------------------------
# Funções anônimas capturam variáveis do escopo onde são criadas.

defmodule Contador do
  def criar(inicio) do
    fn -> inicio end   # captura `inicio`
  end

  def incrementador(passo) do
    fn x -> x + passo end   # captura `passo`
  end
end

ler = Contador.criar(100)
IO.puts(ler.())   # 100

somar_cinco = Contador.incrementador(5)
IO.puts(somar_cinco.(10))   # 15
IO.puts(somar_cinco.(20))   # 25

# ------------------------------------------------------------
# 14. PIPE OPERATOR (|>)
# ------------------------------------------------------------
# Passa o resultado da expressão anterior como primeiro argumento da próxima função.

resultado =
  " Elixir é incrível! "
  |> String.trim()
  |> String.upcase()
  |> String.replace("!", ".")

IO.puts(resultado)   # "ELIXIR É INCRÍVEL."

# Encadeando operações em listas
[1, 2, 3, 4, 5, 6, 7, 8, 9, 10]
|> Enum.filter(&(rem(&1, 2) == 0))
|> Enum.map(&(&1 * &1))
|> Enum.sum()
|> IO.puts()   # 220

# ------------------------------------------------------------
# 15. FUNÇÕES COMO VALORES DE RETORNO
# ------------------------------------------------------------
# Funções podem retornar outras funções (currying parcial manual).

defmodule Multiplicador do
  def criar(fator) do
    fn numero -> numero * fator end
  end
end

dobrar   = Multiplicador.criar(2)
triplicar = Multiplicador.criar(3)

IO.puts(dobrar.(7))     # 14
IO.puts(triplicar.(7))  # 21

# ------------------------------------------------------------
# 16. MÚLTIPLAS CLÁUSULAS EM FUNÇÕES ANÔNIMAS
# ------------------------------------------------------------
# Funções anônimas também suportam múltiplas cláusulas com pattern matching.

descrever = fn
  0         -> "zero"
  x when x > 0 -> "positivo: #{x}"
  x         -> "negativo: #{x}"
end

IO.puts(descrever.(0))    # zero
IO.puts(descrever.(5))    # positivo: 5
IO.puts(descrever.(-3))   # negativo: -3

# ------------------------------------------------------------
# 17. FUNÇÕES E MÓDULOS — __MODULE__ E &__MODULE__.func/n
# ------------------------------------------------------------
# Dentro de um módulo, você pode referenciar o próprio módulo.

defmodule Recursivo do
  def contar(0), do: IO.puts("Fim!")
  def contar(n) do
    IO.puts("#{n}")
    __MODULE__.contar(n - 1)
  end
end

Recursivo.contar(3)

# ------------------------------------------------------------
# 18. DOCUMENTAÇÃO DE FUNÇÕES (@doc e @spec)
# ------------------------------------------------------------

defmodule Documentado do
  @moduledoc """
  Módulo de exemplo com documentação e especificação de tipos.
  """

  @doc """
  Soma dois números inteiros.

  ## Exemplos

      iex> Documentado.somar(2, 3)
      5

  """
  @spec somar(integer, integer) :: integer
  def somar(a, b), do: a + b

  @doc false   # oculta da documentação pública
  def interno, do: :oculto
end

IO.puts(Documentado.somar(2, 3))   # 5
