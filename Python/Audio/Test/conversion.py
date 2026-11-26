from pydub import AudioSegment

audio = AudioSegment.from_file("pcm3244s.wav", format="wav")
audio.export("output.mp3", format="mp3")