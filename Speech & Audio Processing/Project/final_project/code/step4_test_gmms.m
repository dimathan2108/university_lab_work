function results = step4_test_gmms(MODELS, TEST_FEAT_ROOT)
% MODELS: struct from step3_train_gmms
% TEST_FEAT_ROOT: features/Test
% Returns accuracy and confusion matrix

    testMats = dir(fullfile(TEST_FEAT_ROOT, "**", "*.mat"));
    fprintf("Testing on %d files\n", numel(testMats));

    spkList = MODELS.speakers;
    nSpk = numel(spkList);

    yTrue = [];
    yPred = [];

    for i = 1:numel(testMats)
        p = fullfile(testMats(i).folder, testMats(i).name);
        S = load(p, "C", "speakerID");
        X = double(S.C);

        % True label index
        trueIdx = find(strcmp(spkList, S.speakerID), 1);
        if isempty(trueIdx)
            % If test contains speakers not in training, skip
            continue;
        end

        % Score against each speaker model by average log-likelihood
        scores = zeros(nSpk, 1);
        for s = 1:nSpk
            gm = MODELS.gmm{s};
            ll = log(pdf(gm, X) + realmin);  % per frame
            scores(s) = mean(ll);            % normalize by frames
        end

        [~, predIdx] = max(scores);

        yTrue(end+1,1) = trueIdx; 
        yPred(end+1,1) = predIdx; 
    end

    C = confusionmat(yTrue, yPred);
    acc = mean(yTrue == yPred);
    perSpeakerAcc = diag(C) ./ sum(C, 2);

    results.accuracy = acc;
    results.confusion = C;
    results.perSpeakerAcc = perSpeakerAcc;
    results.speakers = spkList;

    fprintf("Accuracy: %.2f%%\n", 100*acc);
end
