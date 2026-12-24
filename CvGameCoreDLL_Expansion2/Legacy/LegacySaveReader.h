#pragma once
#ifndef INCLUDED_LEGACY_SAVE_READER
#define INCLUDED_LEGACY_SAVE_READER

// The exe loads through a stream that decompresses every read it is given on its own, and the gamecore reads one field
// at a time. SaveReader decompresses the save in larger blocks. One reader serves the whole load: the exe passes the
// stream only to the gamecore (game, map, teams, players, then the game's supporting data), so bytes read ahead are
// always read next by the gamecore and nothing else. Only the calls of that load read through it (LegacyStream.h).
//
// Nothing in the save marks its end, and the exe's stream fails when asked for more than the save holds. So the reader
// runs that stream's own read loop (CvZLibStream over an FMemoryStream) on its own state, but stops where the raw data
// ends. If the source is not that stream, there is no reader, and every read goes straight to the source.
namespace Legacy
{
	class SaveReader
	{
	public:
		//! At the start of a load (CvDllGame::Read)
		static void begin(FStream_Type& kSource);
		//! The reader of the running load, or NULL if there is none for this stream
		static SaveReader* get(const FStream_Type& kSource);
		//! After the game's supporting data, the last part of a load
		static void end();

		//! Reads byteCount bytes into buffer; returns the number read.
		unsigned int read(unsigned int byteCount, void* buffer);
		bool atEnd() const;

	private:
		explicit SaveReader(FStream_Type& kSource);
		~SaveReader();
		SaveReader(const SaveReader&);
		SaveReader& operator=(const SaveReader&);

		bool attach();
		unsigned int inflate(char* pOut, unsigned int uiSize);

		FStream_Type& m_kSource;
		void* m_pZStream;
		FStream_Type* m_pRaw;
		unsigned char* m_pInBuffer;
		unsigned char* m_pInflating;
		unsigned char* m_pHashContext;
		char* m_pBuffer;
		unsigned int m_uiPos;
		unsigned int m_uiEnd;
		// Nothing more to read ahead: the save's data has ended, or the next record is one the stream itself refuses.
		// Reads past the buffer then go to the source.
		bool m_bSourceEnded;
	};
}

#endif
