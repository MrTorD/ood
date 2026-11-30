#pragma once

#include "Ellipse.h"
#include "Picture.h"
#include "Rectangle.h"
#include "Triangle.h"
#include <format>
#include <fstream>
#include <sstream>

class PictureSerializer : IShapeVisitor
{
public:
	void Serialize(Picture& picture, const std::string& fileName)
	{
		m_file = std::ofstream(fileName);

		for (size_t i = 0; i < picture.GetShapesCount(); i++)
		{
			picture.GetShape(i).Accept(*this);
		}
	}

	static std::unique_ptr<Picture> Deserialize(const std::string& fileName)
	{
		std::ifstream file(fileName);

		if (!file.is_open())
		{
			throw std::invalid_argument("File can't be opened");
		}

		auto pic = std::make_unique<Picture>();

		std::string str;
		while (std::getline(file, str))
		{
			std::stringstream ss(str);

			std::string shapeName;
			ss >> shapeName;

			pic->AddShape(ReadShape(shapeName, ss, file));
		}

		return pic;
	}

private:
	std::ofstream m_file;

	void Visit(const Rectangle& rect) override
	{
		auto [x, y, w, h] = rect.GetBounds();
		m_file << std::format("rectangle {} {} {} {} {}\n", x, y, w, h, rect.GetColor());
	}

	void Visit(const Ellipse& el) override
	{
		auto [x, y] = el.GetCentre();
		m_file << std::format("ellipse {} {} {} {} {}\n", x, y, el.GetRadiusX(), el.GetRadiusY(), el.GetColor());
	}

	void Visit(const Triangle& tr) override
	{
		auto [x, y, w, h] = tr.GetBounds();

		m_file << std::format("triangle {} {} {} {} {}\n", x, y, w, h, tr.GetColor());
	}

	void Visit(const GroupShape& gr) override
	{
		m_file << std::format("group {}\n", gr.GetShapeCount());

		for (int i = 0; i < gr.GetShapeCount(); i++)
		{
			gr.GetShape(i).Accept(*this);
		}
	}

	struct ShapeData
	{
		std::vector<float> bounds;
		Color color;
	};

	static std::unique_ptr<IShape> ReadShape(const std::string& shapeName, std::stringstream& ss, std::ifstream& file)
	{
		std::unique_ptr<IShape> shape;
		if (shapeName == "group")
		{
			int groupCount;
			ss >> groupCount;
			if (ss.fail())
			{
				throw std::invalid_argument("Invalid count of shapes in group");
			}

			shape = ReadGroup(file, groupCount);
		}
		else
		{
			if (!SHAPES_MAP.contains(shapeName))
			{
				throw std::invalid_argument("Invalid shape name occured");
			}

			auto shapeData = ReadShapeData(ss);
			shape = SHAPES_MAP.at(shapeName)(shapeData);
		}

		return shape;
	}

	static std::unique_ptr<GroupShape> ReadGroup(std::ifstream& file, int shapesCount)
	{
		auto group = std::make_unique<GroupShape>();
		std::string str;
		for (int i = 0; i < shapesCount; i++)
		{
			if (!std::getline(file, str))
			{
				throw std::invalid_argument("Should be strings with shapes info, file end reached");
			}

			std::stringstream ss(str);
			std::string shapeName;
			ss >> shapeName;

			group->AddShape(ReadShape(shapeName, ss, file));
		}

		return group;
	}

	static ShapeData ReadShapeData(std::stringstream& ss)
	{
		std::string str;

		ShapeData shapeData;

		for (int i = 0; i < 4; i++)
		{
			float bound;

			ss >> bound;
			if (ss.fail())
			{
				throw std::invalid_argument("Invalid shape data provided");
			}
			shapeData.bounds.push_back(bound);
		}

		uint32_t color;
		ss >> color;
		if (ss.fail())
		{
			throw std::invalid_argument("Invalid shape data provided");
		}

		shapeData.color = color;

		return shapeData;
	}

	const static inline std::unordered_map<std::string, std::function<std::unique_ptr<Shape>(ShapeData)>> SHAPES_MAP{
		{ "rectangle", [](const ShapeData& data) {
			 if (data.bounds.size() != 4)
			 {
				 throw std::invalid_argument("Invalid arguments while reading rectangle data");
			 }

			 return std::make_unique<Rectangle>(
				 Point(data.bounds[0], data.bounds[1]), data.bounds[2], data.bounds[3], Point(0, 40), data.color);
		 } },

		{ "ellipse", [](const ShapeData& data) {
			 if (data.bounds.size() != 4)
			 {
				 throw std::invalid_argument("Invalid arguments while reading ellipse data");
			 }

			 return std::make_unique<Ellipse>(
				 Point(data.bounds[0], data.bounds[1]), data.bounds[2], data.bounds[3], Point(0, 40), data.color);
		 } },

		{ "triangle", [](const ShapeData& data) {
			 if (data.bounds.size() != 4)
			 {
				 throw std::invalid_argument("Invalid arguments while reading triangle data");
			 }

			 return std::make_unique<Triangle>(
				 Point(data.bounds[0], data.bounds[1]), data.bounds[2], data.bounds[3], Point(0, 40), data.color);
		 } },
	};
};