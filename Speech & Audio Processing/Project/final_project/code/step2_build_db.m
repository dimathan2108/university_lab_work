function db = step2_build_db(FEAT_ROOT)
% FEAT_ROOT = features/Train
% Returns:
% db.speakers : cell array of speaker IDs (char)
% db.X{idx}   : [allFrames x numCoeffs]

    d = dir(FEAT_ROOT);
    d = d([d.isdir]);

    % Keep only real speaker folders (exclude '.' '..' and hidden)
    names = string({d.name});
    keep = names ~= "." & names ~= ".." & ~startsWith(names, ".");
    d = d(keep);

    speakers_str = string({d.name});
    speakers = cellstr(speakers_str);   % convert to cell array of char

    X = cell(numel(speakers), 1);

    for s = 1:numel(speakers)
        spk = speakers{s};
        mats = dir(fullfile(FEAT_ROOT, spk, "*.mat"));

        allFrames = [];
        for k = 1:numel(mats)
            p = fullfile(mats(k).folder, mats(k).name);
            S = load(p, "C");
            allFrames = [allFrames; S.C]; %#ok<AGROW>
        end

        X{s} = allFrames;
        fprintf("Speaker %s: %d frames\n", spk, size(allFrames,1));
    end

    db.speakers = speakers;
    db.X = X;
end
