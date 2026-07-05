OUTPUT_NAME = wavmaker
C_FILES = main.c WAVFile/WAVFile.c WAVFile/WAVSoundSamples.c

build: $(C_FILES)
	gcc -g -Wall $(C_FILES) -o $(OUTPUT_NAME) -lm
clean:
	rm $(OUTPUT_NAME)
run: build
	./$(OUTPUT_NAME)