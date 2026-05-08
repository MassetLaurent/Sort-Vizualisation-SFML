#include<SFML/Graphics.hpp>
#include<SFML/Audio.hpp>

#include"Sorter.h"

int main()
{
	const int SORTER_SIZE = 50;
	const int WIDTH = 1920;
	const int HEIGHT = 1080;
	const float WIDTH_F = float(WIDTH);
	const float HEIGHT_F = float(HEIGHT);

	sf::RenderWindow window(sf::VideoMode({ WIDTH,HEIGHT }), "Sorting algorythm vizualisation ", sf::Style::Default);

	sf::Font font("Res/fonts/font.ttf");
	sf::Text text(font,"Bubble sort");
	text.setFillColor(sf::Color::White);
	text.setCharacterSize(64);
	sf::FloatRect textBounds = text.getGlobalBounds();
	text.setPosition({ WIDTH / 2.f - textBounds.size.x / 2.f, 0.f });

	sf::SoundBuffer b1("Res/Audio/compare.mp3");
	sf::Sound swapSound(b1);
	sf::Sound compareSound(b1);
	compareSound.setVolume(15);

	Sounds sounds = { swapSound, compareSound };

	Sorter sorter(SORTER_SIZE, { WIDTH_F , HEIGHT_F }, sounds);

	sorter.bubbleSort();
	//sorter.resetVertices();

	sf::Text comparisonText(font, "Comparison : 0000000");
	comparisonText.setCharacterSize(48);
	sf::FloatRect comparisonTextBounds = comparisonText.getGlobalBounds();
	comparisonText.setPosition({ WIDTH / 2.f - comparisonTextBounds.size.x / 2.f, HEIGHT_F / 2.f + 420.f });

	sf::Text swapsText(font, "Swaps : 0000000");
	swapsText.setCharacterSize(48);
	sf::FloatRect swapsTextBounds = comparisonText.getGlobalBounds();
	swapsText.setPosition({ WIDTH / 2.f - swapsTextBounds.size.x / 2.f, HEIGHT_F / 2.f + 480.f });


	sf::Clock clock;
	float dt = 0.016f;

	while (window.isOpen())
	{
		while (const std::optional event = window.pollEvent())
		{
			if (event->is<sf::Event::Closed>()) 
			{
				window.close();			
			}
			else if (const auto* keyPressed = event->getIf<sf::Event::KeyPressed>())
			{
				switch (keyPressed->scancode)
				{
				case sf::Keyboard::Scancode::Num1:
					sorter.restart();
					sorter.bubbleSort();
					text.setString("Bubble Sort");
					textBounds = text.getGlobalBounds();
					text.setPosition({ WIDTH / 2.f - textBounds.size.x / 2.f, 0.f});
					break;
				case sf::Keyboard::Scancode::Num2:
					sorter.restart();
					sorter.selectionSort();
					text.setString("Selection Sort");
					textBounds = text.getGlobalBounds();
					text.setPosition({ WIDTH / 2.f - textBounds.size.x / 2.f, 0.f});
					break;
				case sf::Keyboard::Scancode::Num3:
					sorter.restart();
					sorter.insertionSort();
					text.setString("Insertion Sort");
					textBounds = text.getGlobalBounds();
					text.setPosition({ WIDTH / 2.f - textBounds.size.x / 2.f, 0.f});
					break;
				case sf::Keyboard::Scancode::Num4:
					sorter.restart();
					sorter.quickSort(0, SORTER_SIZE - 1);
					text.setString("Quick Sort");
					textBounds = text.getGlobalBounds();
					text.setPosition({ WIDTH / 2.f - textBounds.size.x / 2.f, 0.f});
					break;
				case sf::Keyboard::Scancode::Num5:
					sorter.restart();
					sorter.mergeSort(0, SORTER_SIZE-1);
					text.setString("Merge Sort");
					textBounds = text.getGlobalBounds();
					text.setPosition({ WIDTH / 2.f - textBounds.size.x / 2.f, textBounds.position.y });
					break;

				case sf::Keyboard::Scancode::Escape:
					window.close();
					break;
				default:
					break;
				}
			}
		
		
		}

		window.clear();
		sorter.update(dt);

		std::string sComparisons = std::to_string(sorter.getComparisons());
		sComparisons = std::string(6 - sComparisons.length(), '0') + sComparisons;
		comparisonText.setString("Comparisons: " + sComparisons);

		std::string sSwaps = std::to_string(sorter.getSwaps());
		sSwaps = std::string(6 - sSwaps.length(), '0') + sSwaps;
		swapsText.setString("Swaps: " + sSwaps);
		
		window.draw(sorter);
		window.draw(text);
		window.draw(comparisonText);
		window.draw(swapsText);
		window.display();
		dt = clock.restart().asSeconds();
	}
	return 0;
}