#include <SFML/Graphics.hpp>
#include <iostream>
#include <conio.h>
#include <fstream>
#include <stdio.h>
#include <math.h>
#include<Windows.h>
struct stitch {int xposition; int yposition; struct stitch* next; };
int main()
{
	int winsize,grid_size , max_size, stitch_color, curs_color, grid_color, text_pos , text_size, encoding_identifier;
	std::ifstream filein("info.txt");
	if (!filein.eof())	{filein >> winsize >> grid_size >> max_size >> stitch_color >> curs_color >> grid_color >> text_pos >> text_size >> encoding_identifier;}
	filein.close();
	SetConsoleCP(encoding_identifier);
	SetConsoleOutputCP(encoding_identifier);
	std::cout << "Инструкция по работе с программой:\nДля отображения сетки нажмите t, для скрытия - r;\nИзменить положение сетки вверх - w, вниз - s, вправо - d, влево - a;"\
		<<"\nПоставить точку - левая кнопка мыши или enter; \nУдалить точку - backspace; \nИзменить положение рисунка - стрелки; \nЗакрыть окно - escape.\n"\
		<<"Приблизить или отдалить - колёсико мыши\nСбросить масштаб - delete\nМаксимальная длина стежка = "<<max_size<<"\n";
	sf::View view;
	view.setSize(winsize, winsize);
	int first_tape = 0,grid=0, offsety=0,offsetx=0;
	stitch* head = NULL, * p = NULL, * tail = NULL, * t = NULL, * d = NULL, * a = NULL, * b=NULL;
	sf::RenderWindow window(sf::VideoMode(winsize,winsize), "Stitch");
	sf::Font font;
	font.loadFromFile("arial.ttf");
	sf::Text txt,txt1,txt2;
	txt.setFont(font); txt1.setFont(font); txt2.setFont(font);
	txt.setPosition(text_pos, text_pos); txt1.setPosition(text_pos, text_pos+ text_size); txt2.setPosition(text_pos, text_pos+ text_size*2);
	txt.setCharacterSize(text_size); txt1.setCharacterSize(text_size); txt2.setCharacterSize(text_size);
	int xcache1 = 0, ycache1 = 0;
	filein.open("stitch.txt");
	if (filein.peek()!=EOF)
	{
		head = new stitch;
		int x, y = 0;
		filein >> x >> y;
		head->xposition = x;
		head->yposition = y;
		head->next = NULL;
		tail = head;
		first_tape = 1;
		xcache1 += tail->xposition;
		ycache1 += tail->yposition;
		while (!filein.eof())
		{
			p = new stitch;
			filein >> x >> y;
			p->xposition = x;
			p->yposition = y;
			p->next = NULL;
			tail->next = p;
			tail = p;
			xcache1 += tail->xposition;
			ycache1 += tail->yposition;
		}
		a = head;
		while (a->next != NULL)
		{
			b = a;
			a = a->next;
		}
		b->next = a->next;
		xcache1 -= a->xposition;
		ycache1 -= a->yposition;
		delete a;
		tail = b;
		a = head;
	}
	while (window.isOpen())
	{
		sf::Event event;
		sf::Vector2i mp = sf::Mouse::getPosition(window);
		while (window.pollEvent(event))
		{
			if (event.type == sf::Event::MouseWheelScrolled)
			{
				if (event.mouseWheelScroll.delta < 0)
					view.zoom(1.1f); 
				else if (event.mouseWheelScroll.delta > 0)
					view.zoom(0.9f);
			}
			else if (event.key.code == sf::Keyboard::Delete){view.setSize(winsize, winsize);}
			else if (event.type == sf::Event::Closed || event.key.code == sf::Keyboard::Escape) { window.close(); }
			else if (event.type != sf::Event::MouseWheelScrolled && (event.key.code == sf::Mouse::Button::Left || event.key.code == sf::Keyboard::Enter))
			{
				if (first_tape == 0)
				{
					head = new stitch;
					head->xposition = mp.x;
					head->yposition = mp.y;
					head->next = NULL;
					tail = head;
					first_tape = 1;
				}
				else if(sqrt(pow(mp.x-xcache1,2)+pow(mp.y-ycache1,2))<max_size)
				{
					p = new stitch; //изменение
					p->xposition = (mp.x - xcache1);
					p->yposition = (mp.y - ycache1);
					p->next = NULL;
					tail->next = p;
					tail = p;
				}
				xcache1 += tail->xposition;
				ycache1 += tail->yposition;
			}
			else if (event.key.code == sf::Keyboard::BackSpace)
			{
				a = head;
				while (a->next != NULL)
				{
					b = a;
					a = a->next;
				}
				b->next = a->next;
				xcache1 -= a->xposition;
				ycache1 -= a->yposition;
				delete a;
				tail = b;
				a = head;
			}
			else if (event.key.code == sf::Keyboard::Up) { head->yposition -= 1; ycache1 -= 1; }
			else if (event.key.code == sf::Keyboard::Down) { head->yposition += 1; ycache1 += 1; }
			else if (event.key.code == sf::Keyboard::Left) { head->xposition -= 1; xcache1 -= 1; }
			else if (event.key.code == sf::Keyboard::Right) { head->xposition += 1; xcache1 += 1; }
			else if (event.key.code == sf::Keyboard::R ){grid = 0;}
			else if (event.key.code == sf::Keyboard::T)	{grid = 1;}
			else if (event.key.code == sf::Keyboard::W){offsety -= 1;}
			else if (event.key.code == sf::Keyboard::S){offsety += 1;}
			else if (event.key.code == sf::Keyboard::A){offsetx -= 1;}
			else if (event.key.code == sf::Keyboard::D){offsetx += 1;}
		}
		window.clear();
		window.setView(view);
			for (int counter_of_line = 0; counter_of_line < winsize / grid_size; counter_of_line++)
			{
				sf::Vertex line[] =
				{ sf::Vertex(sf::Vector2f(0,counter_of_line * grid_size+offsety),\
					sf::Color(grid_color, grid_color, grid_color)),sf::Vertex(sf::Vector2f(grid*winsize,counter_of_line * grid_size+offsety),sf::Color(grid_color, grid_color, grid_color)) };
				window.draw(line, 2, sf::Lines);
				sf::Vertex line1[] =
				{ sf::Vertex(sf::Vector2f(counter_of_line * grid_size+offsetx,0),\
					sf::Color(grid_color, grid_color, grid_color)),sf::Vertex(sf::Vector2f(counter_of_line * grid_size+offsetx,grid*winsize),sf::Color(grid_color, grid_color, grid_color)) };
				window.draw(line1, 2, sf::Lines);
			}
		if (tail != NULL)
		{
			d = head->next;
			int xcache=head->xposition, ycache = head->yposition;
			while (d!= NULL && first_tape==1)
			{ 
				sf::Vertex line[] =
				{ sf::Vertex(sf::Vector2f(xcache,ycache),\
					sf::Color(stitch_color, 0, stitch_color)),sf::Vertex(sf::Vector2f(xcache+ d->xposition,ycache+ d->yposition),sf::Color(stitch_color, 0, stitch_color)) };
				window.draw(line, 2, sf::Lines);
				xcache += d->xposition;
				ycache += d->yposition;
				d = d->next;
			}
			if (sqrt(pow((mp.y - ycache), 2) + pow((mp.x - xcache), 2)) <= max_size)
			{
				sf::Vertex line[] =
				{ sf::Vertex(sf::Vector2f(xcache,ycache),\
					sf::Color(curs_color, curs_color, 0)),sf::Vertex(sf::Vector2f(mp.x,mp.y),sf::Color(curs_color, curs_color, 0)) };
				window.draw(line, 2, sf::Lines);
				int x =mp.x - xcache;
				int y = mp.y - ycache;
				int rast = sqrt(pow(x, 2) + pow(y, 2));
				txt.setString(std::to_string(x));
				txt1.setString(std::to_string(y));
				txt2.setString(std::to_string(rast));
				window.draw(txt);
				window.draw(txt1);
				window.draw(txt2);
			}
		}
		window.display();
	}
	p = head;
	while (p != NULL) { std::cout << "x: " << p->xposition << " y: " << p->yposition << "\n"; p = p->next; p = p->next; }
	int choice;
	std::cout << "Хотите сохранить файл?\n1.Да\n2.Нет\n";
	std::cin >> choice;
	if (choice == 1)
	{
		std::ofstream fileout;
		fileout.open("stitch.txt"); //изменение информации в файле
		p = head;
		while (p != NULL) { fileout << p->xposition << " " << p->yposition << "\n"; p = p->next; }
		fileout.close();
	}
	return 0;
}