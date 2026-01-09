#pragma once

using namespace System;
using namespace System::Data;
using namespace System::IO;

typedef unsigned long long LL;

namespace Filee {
	public ref class FileN
	{
	private:
		FileStream^ fs;
		BinaryReader^ read;
		
		void set_name(const wchar_t* filename);
	public:
		FileN() { isopen = 0; isdescr = 0; }
		~FileN() { isopen = 0; isdescr = 0; }
		bool get_op() { return isopen; }
		array<unsigned char>^ file;
		String^ name;
		LL size;


		bool isdescr;
		bool isopen;
		bool openf(String^ filename);
		bool writef(String^ outfilename);
		bool close();
	};
}

#pragma once


