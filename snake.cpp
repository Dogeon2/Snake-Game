#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <Windows.h>
#include <string>

int score = 0;
int maxScore = 0;
int derrotas = 0;
int vitorias = 0;
int mapX = 20;
int mapY = 20;


enum class Direction { NONE, UP, DOWN, LEFT, RIGHT };

enum class Resultado { VITORIA, DERROTA };

struct Position {
	int x = 0;
	int y = 0;
};

struct Player {
	Position snake{ mapX / 3, mapY / 2 };
	std::vector<Position> parts{ { snake.x - 1 , snake.y }, };
	Direction dir = Direction::NONE;
};

void input(struct Player& player)
{

	if ((GetAsyncKeyState('W') & 0x8000) || (GetAsyncKeyState(VK_UP) & 0x8000)) {
		if (player.dir != Direction::DOWN) {
			player.dir = Direction::UP;
		}
	}

	else if ((GetAsyncKeyState('S') & 0x8000) || (GetAsyncKeyState(VK_DOWN) & 0x8000)) {
		if (player.dir != Direction::UP) {
			player.dir = Direction::DOWN;
		}
	}

	else if ((GetAsyncKeyState('A') & 0x8000) || (GetAsyncKeyState(VK_LEFT) & 0x8000)) {
		if (player.dir != Direction::RIGHT) {
			player.dir = Direction::LEFT;
		}
	}

	else if ((GetAsyncKeyState('D') & 0x8000) || (GetAsyncKeyState(VK_RIGHT) & 0x8000)) {
		if (player.dir != Direction::LEFT) {
			player.dir = Direction::RIGHT;
		}
	}
}

void inputTeste(Direction& dir)
{
	std::string linha;
	std::getline(std::cin, linha);

	if (linha.empty())
		return; // só Enter: mantém a direção atual

	char c = linha[0];

	if ((c == 'w' || c == 'W') && dir != Direction::DOWN)
		dir = Direction::UP;
	else if ((c == 's' || c == 'S') && dir != Direction::UP)
		dir = Direction::DOWN;
	else if ((c == 'a' || c == 'A') && dir != Direction::RIGHT)
		dir = Direction::LEFT;
	else if ((c == 'd' || c == 'D') && dir != Direction::LEFT)
		dir = Direction::RIGHT;
}

void move(struct Player& player, int& x, int& y)
{
	switch (player.dir)
	{
	case Direction::UP:
		y++;
		break;
	case Direction::DOWN:
		y--;
		break;
	case Direction::LEFT:
		x--;
		break;
	case Direction::RIGHT:
		x++;
		break;
	}
}

// Reseta a posição do jogador e adiciona um ponto a variavel desejada.
void playerReset(enum Resultado resultado, int& value, struct Player& player, int mapX, int mapY)
{
	system("cls");

	switch (resultado)
	{
	case Resultado::VITORIA:
		std::cout << "\t\tParabéns você venceu!" << "\n\n" << "\t Pressione [ENTER] para Reiniciar";
		break;
	case Resultado::DERROTA:
		std::cout << "\t\tGame Over" << "\n\n" << "\t Pressione [ENTER] para Reiniciar";
		break;
	}

	while (!(GetAsyncKeyState(VK_RETURN) & 0x8000)) {
		Sleep(30);
	}
	player.dir = Direction::NONE;
	player.snake.x = mapX / 3;
	player.snake.y = mapY / 2;
	score = 0;
	value++;
	player.parts.clear();
	player.parts.push_back({ player.snake.x - 1, player.snake.y });
}

// Verifica a posição de cada parte do jogador e quando ele encontra uma parte do corpo em uma coordenada especifica ele retorna true, caso não encontre ele retorna false.
// se for True desenha a parte se for False não desenha nada
	bool bodyCheck(int cellX, int cellY, struct Player& player)
{
	for (Position part : player.parts) {
		if (part.x == cellX && part.y == cellY)
			return true;
	}
	return false;
}

//atualiza o vetor do jogador fazendo o corpo do jogador seguir a cabeça
//essa função faz isso fazendo a parte anterior do corpo ter as mesmas coordenadas da parte da frente e faz isso para todas as partes do corpo.
void bodyUpdate(struct Player& player) {
	Position temp = player.snake;

	for (Position& part : player.parts) {
		Position valorAntigo = part;
		part = temp;
		temp = valorAntigo;
	}
}

bool checkCollisionSelf(const struct Player& player) {
	for (const Position& part : player.parts) {
		if (part.x == player.snake.x && part.y == player.snake.y)
			return true;
	}
	return false;
}


// checa a pontuação.
void scoreCheck(int& score, int& maxScore)
{
	if (score > maxScore)
		maxScore = score;
}

std::vector<std::vector<std::string>> map = {};

// cria um mapa usando o x como largura e o y como altura e com isso cria um array 2d onde cada posição do array é uma celula do mapa.
void createMap(int mapX, int mapY)
{
	for (int y = mapY; y >= 0; y--)
	{
		std::vector<std::string> linha;

		for (int x = 0; x <= mapX; x++)
		{
			linha.push_back("#");
		}
		map.push_back(linha);
	}

}

// printa o mapa percorrendo cada celula que ele tem
void printMap(const std::vector<std::vector<std::string>>& map, Position food, const Player& player)
{
	system("cls");
	// itera de trás pra frente assim o a primeira linha do mapa recebe o valor mais alto do y
	// e conforme desce o y vai diminuindo assim o mapa é desenhado de acordo com o plano cartesiano.
	for (auto it = map.rbegin(); it != map.rend(); ++it)
	{
		std::cout << "\t";
		for (const std::string& celula : *it)
		{
			std::cout << celula;
		}
		std::cout << '\n';
	}

	std::cout << "\n";
	std::cout << "\t  Player X:" << player.snake.x << '\t' << "Score:" << score << "\n";
	std::cout << " \t  Player Y:" << player.snake.y << '\t' << "Max Score:" << maxScore << "\n";
	std::cout << "\n";
	std::cout << "\t   Food X:" << food.x << '\t' << "Vitorias:" << vitorias << '\n';
	std::cout << "\t   Food Y:" << food.y << '\t' << "Derrotas:" << derrotas << '\n';
	std::cout << "\n\t     Controles: W A S D";
	
}

//procura por um item especifico no mapa e retorna a posição dele.
//eu usei isso aq pra procurar celulas vazias para gerar uma fruta assim a fruta sempre é gerada em uma celula vazia.
std::vector<Position> search(const std::vector<std::vector<std::string>>& map, std::initializer_list<std::string> searching)
{
	std::vector<Position> positions;

	int y = 0;
	for (const std::vector<std::string>& linha : map)
	{
		int x = 0;
		for (const std::string& celula : linha)
		{

			for (const std::string& item : searching)
			{
				if (celula == item)
				{
					Position pos = { x, y };
					positions.push_back(pos);
					break;
				}
			}
			x++;
		}
		y++;
	}

	return positions;
}

//essa função usa o search para criar um vetor com todas as posições vazias.
//e depois dá uma posição á fruta escolhendo aleatoriamente uma posição do vetor de celulas vazias.
void generateFood(Position& food)
{
	std::vector<Position> emptyPositions = search(map, { " " });

	int randomIndex = std::rand() % emptyPositions.size();

	food = emptyPositions[randomIndex];

}

// o update ele desenha cada parte do mapa, celulas vazias, comida, player e seu corpo
// essa função faz isso usando um for para percorrer o array 2d assim ele consegue desenhar cada celula direto

void update(struct Player& player, Position food, int mapX = 0, int mapY = 0) {
	for (int y = mapY; y >= 0; y--)
	{
		for (int x = 0; x <= mapX; x++)
		{
			if (y == 0 || y == mapY || x == 0 || x == mapX)
				map[y][x] = '#';
			else if (x == player.snake.x && y == player.snake.y)
				map[y][x] = 'O';
			else if (x == food.x && y == food.y)
				map[y][x] = "F";
			else if (bodyCheck(x, y, player))
				map[y][x] = 'N';
			else
				map[y][x] = ' ';
		}
	}
}

bool checkVictory(const struct Player& player, const int& mapX, const int& mapY) {
	if (player.parts.size() + 2 >= ((mapX - 1) * (mapY - 1)))
		return true;
	else
		return false;
}

// inicializa a posição da comida pois ela está preste a ser usada na função update e se ela não estiver inicializada o programa vai dar erro.
Position food{0, 0};
Player player{};

void resetGame(enum class Resultado resultado)
{
	if (resultado == Resultado::DERROTA)
	{
		playerReset(resultado, derrotas, player, mapX, mapY);
	}
	else if (resultado == Resultado::VITORIA)
	{
		playerReset(resultado, vitorias, player, mapX, mapY);
	}
	update(player, food, mapX, mapY);
	generateFood(food);
}

int main() {
	// aqui dentro fica toda a logica do jogo fazendo um loop e chamando as funções
	std::srand(static_cast<unsigned int>(std::time(nullptr)));

	createMap(mapX, mapY);
	update(player, food, mapX, mapY);
	generateFood(food);

	// tela de inicio
	std::cout << "\t\t Snake Game \n \t Pression [ENTER] para iniciar";

	while (!GetAsyncKeyState(VK_RETURN) & 0x8000) {
		Sleep(30);
	}

	while (true)
	{
		if (checkCollisionSelf(player))
		{ 
			resetGame(Resultado::DERROTA);
		}
		else
		{ 
			update(player, food, mapX, mapY);

			printMap(map, food, player);
			// enquanto o jogador não der nenhum input a cobra fica parada
			input(player);
			if (player.dir != Direction::NONE)
			{
				int& x = player.snake.x;
				int& y = player.snake.y;

			
				bodyUpdate(player);
				move(player, x, y);

				// pra cobrinha não sair fora do mapa ele verifica se o x ou o y é maior que o tamanho do mapa
				// se for ele perde pois bateu na parede.
				if (player.snake.x >= mapX || player.snake.x == 0 || player.snake.y >=  mapY || player.snake.y == 0)
				{
					resetGame(Resultado::DERROTA);
				}

				//se a posição da cobrinha for igual a posição da comida ele gera uma nova comida
				if (player.snake.x == food.x && player.snake.y == food.y)
				{
					if (checkVictory(player, mapX, mapY))
					{
						resetGame(Resultado::VITORIA);
					}
					else
					{ 
						generateFood(food);
						//pontuação
						score++;
						//adiciona uma parte a cobrinha
						Position ultimo = player.parts.back();
						player.parts.push_back(ultimo);
						scoreCheck(score, maxScore);
					}
				}
			}
			Sleep(90);
		}
	}
}