/*
	Copyright (c) 2010 Ilari Pihlajisto

	Permission is hereby granted, free of charge, to any person
	obtaining a copy of this software and associated documentation
	files (the "Software"), to deal in the Software without
	restriction, including without limitation the rights to use,
	copy, modify, merge, publish, distribute, sublicense, and/or sell
	copies of the Software, and to permit persons to whom the
	Software is furnished to do so, subject to the following
	conditions:

	The above copyright notice and this permission notice shall be
	included in all copies or substantial portions of the Software.

	THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND,
	EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES
	OF MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE AND
	NONINFRINGEMENT. IN NO EVENT SHALL THE AUTHORS OR COPYRIGHT
	HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER LIABILITY,
	WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING
	FROM, OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR
	OTHER DEALINGS IN THE SOFTWARE.
*/
#ifndef JSON_TESTDATA_H
#define JSON_TESTDATA_H

#include <QVariant>

class JsonTestData
{
public:
	static QVariant sample1()
	{
		QVariantList list;
		list << "GML" << "XML";

		QVariantMap glossDef;
		glossDef["para"] = "A meta-markup language, used to create markup "
				   "languages such as DocBook.";
		glossDef["GlossSeeAlso"] = list;

		QVariantMap glossEntry;
		glossEntry["ID"] = "SGML";
		glossEntry["SortAs"] = "SGML";
		glossEntry["GlossTerm"] = "Standard Generalized Markup Language";
		glossEntry["Acronym"] = "SGML";
		glossEntry["Abbrev"] = "ISO 8879:1986";
		glossEntry["GlossDef"] = glossDef;
		glossEntry["GlossSee"] = "markup";

		QVariantMap glossList;
		glossList["GlossEntry"] = glossEntry;

		QVariantMap glossDiv;
		glossDiv["title"] = "S";
		glossDiv["GlossList"] = glossList;

		QVariantMap glossary;
		glossary["title"] = "example glossary";
		glossary["GlossDiv"] = glossDiv;

		QVariantMap map;
		map["glossary"] = glossary;

		return QVariant(map);
	}
	static QVariant sample2()
	{
		QVariantList list;

		QVariantMap map;

		QVariantMap tmp;
		tmp["id"] = "1001";
		tmp["type"] = "Regular";
		list << tmp;

		tmp["id"] = "1002";
		tmp["type"] = "Chocolate";
		list << tmp;

		tmp["id"] = "1003";
		tmp["type"] = "Blueberry";
		list << tmp;

		tmp["id"] = "1004";
		tmp["type"] = "Devil's Food";
		list << tmp;

		QVariantMap batter;
		batter["batter"] = list;

		map["id"] = "0001";
		map["type"] = "donut";
		map["name"] = "Cake";
		map["ppu"] = 0.55;
		map["batters"] = batter;


		list.clear();
		tmp["id"] = "5001";
		tmp["type"] = "None";
		list << tmp;

		tmp["id"] = "5002";
		tmp["type"] = "Glazed";
		list << tmp;

		tmp["id"] = "5005";
		tmp["type"] = "Sugar";
		list << tmp;

		tmp["id"] = "5007";
		tmp["type"] = "Powdered Sugar";
		list << tmp;

		tmp["id"] = "5006";
		tmp["type"] = "Chocolate with Sprinkles";
		list << tmp;

		tmp["id"] = "5003";
		tmp["type"] = "Chocolate";
		list << tmp;

		tmp["id"] = "5004";
		tmp["type"] = "Maple";
		list << tmp;

		map["topping"] = list;

		list.clear();
		list << map;

		return QVariant(list);
	}
};

#endif // JSON_TESTDATA_H
