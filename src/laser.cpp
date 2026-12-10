#include <cstdint>
#include <own/nmath.h>
#include <own/glindex.h>
#include <own/laser.h>
#include <glm/vec2.hpp>
using namespace glm;
namespace Laser {
	float x[MAX_LASER];
	float y[MAX_LASER];
	uint8_t dir[MAX_LASER];
	uint16_t count;
	vec2 n_v[MAX_LASER*MAX_LASER_LENGTH];
	GLsizei first[MAX_LASER*2];
	GLsizei counts[MAX_LASER*2];
	GLsizei head[MAX_LASER];
	GLsizei head2[MAX_LASER];
	GLsizei length[MAX_LASER];
}
using namespace Laser;
using namespace LaserRender;

int new_laser() {
	x[count] = 0;
	y[count] = count * -.06;
	dir[count] = 0;
	head[count] = 0;
	head2[count] = 200 * count;
	length[count] = 0;
	first[count] = count * 100;
	count++;
	return 0;
}
#include <iostream>
void laserLoop() {
	static int ins = new_laser();
	static int ins2 = new_laser();
	static int a = 0;
	static float w = 0.03;

	glBindTexture(GL_TEXTURE_2D, LaserRender::TEX);


	for (size_t i = 0; i < count; i++)
	{
		float icos = n_cos(dir[i]), isin = n_sin(dir[i]);
		x[i] += icos * time_step;
		y[i] += isin * time_step;

		do {
			size_t j = (head[i] + a) * 2;
			n_v[j] = { x[i] + isin * w, y[i] - icos * w };
			n_v[j + 1] = { x[i] - isin * w, y[i] + icos * w };

			head[i]++;
			head[i] %= 100;
		} while (head[i] == 0); //si es el extremo, copia el valor al incio

		head2[i] = 200 * i + head[i] * 2;

		length[i]++;
		if (length[i] > 100) length[i] = 100;

		dir[i]+=2;
		counts[i] = (length[i] - head[i]) * 2;

		a += 100;
	}
	a = 0;

	glUniform1uiv(U_HEAD, count, (const GLuint*)head);
	glUniform1uiv(U_LEN, count, (const GLuint*)length);

	glBindBuffer(GL_SHADER_STORAGE_BUFFER, SSBO);
	glBufferSubData(
		GL_SHADER_STORAGE_BUFFER,
		0,              // offset en bytes
		sizeof(vec2) * count * MAX_LASER_LENGTH*2,  // cantidad de bytes
		n_v           // datos
	);

	glMultiDrawArrays(
		GL_TRIANGLE_STRIP,
		first,
		head2,
		count
	);

	glMultiDrawArrays(
		GL_TRIANGLE_STRIP,
		head2,
		counts,
		count
	);
}