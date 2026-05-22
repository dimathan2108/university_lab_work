function step1_extract_all(DATA_ROOT, OUT_ROOT)
% Recursively finds wav files and writes MFCC .mat next to OUT_ROOT
% OUT_ROOT should be features/Train or features/Test

    if ~exist(OUT_ROOT, "dir")
        mkdir(OUT_ROOT);
    end

    wavs = dir(fullfile(DATA_ROOT, "**", "*.wav"));
    fprintf("Found %d wav files under %s\n", numel(wavs), DATA_ROOT);

    for i = 1:numel(wavs)
        wavPath = fullfile(wavs(i).folder, wavs(i).name);

        % Speaker label = parent folder name (common)
        [~, speakerID] = fileparts(wavs(i).folder);

        % Create speaker folder in output
        speakerOutDir = fullfile(OUT_ROOT, speakerID);
        if ~exist(speakerOutDir, "dir")
            mkdir(speakerOutDir);
        end

        % Read audio
        [x, fs] = audioread(wavPath);

        % Extract MFCC
        C = extract_mfcc_file(x, fs);  % [frames x coeffs]

        % Save .mat with same base name
        [~, base, ~] = fileparts(wavs(i).name);
        outMat = fullfile(speakerOutDir, base + ".mat");

        save(outMat, "C", "fs", "wavPath", "speakerID");
    end

    fprintf("Saved MFCC .mat files to %s\n", OUT_ROOT);
end
