#include <iostream>
#include "Filee.h"


void Filee::FileN::set_name(const wchar_t* filename)
{
	int len = 0;
	int stop = wcslen(filename);
	while (filename[stop] != '\\')
	{
		stop--;
		len++;
	}
	if (name)
		name = name->Remove(0);
	for (int i = 0, j = stop + 1; i < len; i++, j++)
		name += filename[j];
}

bool Filee::FileN::openf(String^ filename)
{
	try
	{
		fs = File::Open(filename, FileMode::Open);
	}
	catch (IOException^)
	{
		return 1;
	}
	size = fs->Length;
	read = gcnew BinaryReader(fs);
	try
	{
		file = read->ReadBytes(size);
	}
	catch (IOException^)
	{
		return 1;
	}
	isopen = 1;
	isdescr = 0;
	using namespace System::Runtime::InteropServices;
	set_name((wchar_t*)(void*)Marshal::StringToHGlobalUni(filename));
	return 0;
}

bool Filee::FileN::writef(String^ outfilename)
{
	try
	{
		fs = File::Open(outfilename, FileMode::Create);
	}
	catch (IOException^)
	{
		return 1;
	}
	isdescr = 0;
	BinaryWriter write(fs);
	write.Write(file);
	write.Close();
	fs->Close();
	return 0;
}

bool Filee::FileN::close()
{
	if (isopen == 1)
	{
		if (isdescr == 0)
		{
			fs->Close();
			read->Close();
		}
		name = nullptr;
		size = 0;
		delete file;
		isopen = 0;

		return 0;
	}
	else
		return 1;
}
