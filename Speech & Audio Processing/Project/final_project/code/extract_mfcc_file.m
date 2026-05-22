function C = extract_mfcc_file(x, fs)
% Extract MFCCs using 20ms window and 5ms hop (old mfcc() signature compatible)

    % Convert to mono
    if size(x,2) > 1
        x = mean(x, 2);
    end

    % Pre-emphasis (optional)
    preEmph = 0.97;
    x = filter([1 -preEmph], 1, x);

    win_ms = 0.020;   % 20 ms
    hop_ms = 0.005;   % 5 ms

    winLength = round(win_ms * fs);
    hopLength = round(hop_ms * fs);
    overlapLength = winLength - hopLength;

    numCoeffs = 13;

    % Your mfcc() wants a WINDOW VECTOR, not WindowLength
    w = hamming(winLength, "periodic");

    C = mfcc(x, fs, ...
        "Window", w, ...
        "OverlapLength", overlapLength, ...
        "NumCoeffs", numCoeffs, ...
        "LogEnergy", "Ignore");

    % Cepstral mean normalization (recommended)
    C = C - mean(C, 1);
end
