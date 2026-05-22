clear; clc;

addpath(genpath(fileparts(mfilename('fullpath'))));

% ================= PATHS =================
DATASET_ROOT = fullfile("..","data","TIMIT_Speaker");
TRAIN_WAV_ROOT = fullfile(DATASET_ROOT,"Train");
TEST_WAV_ROOT  = fullfile(DATASET_ROOT,"Test");

FEAT_ROOT = fullfile("..","features");
TRAIN_FEAT_ROOT = fullfile(FEAT_ROOT,"Train");
TEST_FEAT_ROOT  = fullfile(FEAT_ROOT,"Test");

MODEL_ROOT = fullfile("..","models");
RESULT_ROOT = fullfile("..","results");

if ~exist(MODEL_ROOT,"dir"), mkdir(MODEL_ROOT); end
if ~exist(RESULT_ROOT,"dir"), mkdir(RESULT_ROOT); end

% ================= STEP 1: MFCC EXTRACTION =================
% Run ONCE. Comment out after first successful run.
disp("Extracting MFCC features...");
step1_extract_all(TRAIN_WAV_ROOT, TRAIN_FEAT_ROOT);
step1_extract_all(TEST_WAV_ROOT,  TEST_FEAT_ROOT);

% ================= STEP 2: BUILD TRAIN DATABASE =================
disp("Building training database...");
dbTrain = step2_build_db(TRAIN_FEAT_ROOT);

% ================= EXPERIMENTS =================
numMixturesList = [8 16 32];
allResults = struct();

for m = 1:numel(numMixturesList)

    numMix = numMixturesList(m);
    fprintf("\n==============================\n");
    fprintf(" Training GMMs with %d mixtures\n", numMix);
    fprintf("==============================\n");

    % ----- Train -----
    opts = statset("MaxIter",200,"TolFun",1e-4,"Display","final");

    models = struct();
    models.speakers = dbTrain.speakers;
    models.numMix = numMix;
    models.gmm = cell(numel(dbTrain.speakers),1);

    for s = 1:numel(dbTrain.speakers)
        X = double(dbTrain.X{s});

        models.gmm{s} = fitgmdist(X, numMix, ...
            "CovarianceType","diagonal", ...
            "RegularizationValue",1e-6, ...
            "Options",opts, ...
            "Replicates",2);
    end

    save(fullfile(MODEL_ROOT, sprintf("gmms_%d.mat", numMix)), "models");

    % ----- Test -----
    results = step4_test_gmms(models, TEST_FEAT_ROOT);

    % ----- Per-speaker accuracy -----
    C = results.confusion;
    perSpeakerAcc = diag(C) ./ sum(C,2);
    results.perSpeakerAcc = perSpeakerAcc;

    % ----- Confusion analysis -----
    fprintf("\nConfusion analysis for %d mixtures:\n", numMix);
    for i = 1:size(C,1)
        for j = 1:size(C,2)
            if i ~= j && C(i,j) > 0
                fprintf("Speaker %s confused with %s (%d times)\n", ...
                    results.speakers{i}, results.speakers{j}, C(i,j));
            end
        end
    end

    % ----- Store -----
    allResults(m).numMixtures = numMix;
    allResults(m).accuracy = results.accuracy;
    allResults(m).confusion = C;
    allResults(m).perSpeakerAcc = perSpeakerAcc;

    fprintf("Overall accuracy (%d mixtures): %.2f%%\n", ...
        numMix, 100*results.accuracy);
end

save(fullfile(RESULT_ROOT,"all_results.mat"), "allResults");

fprintf("\n=== Exporting readable experiment results ===\n");

numExp = numel(allResults);

mixtures = zeros(numExp,1);
accuracies = zeros(numExp,1);

for i = 1:numExp
    mixtures(i) = allResults(i).numMixtures;
    accuracies(i) = allResults(i).accuracy;
end

%% ===== Text experiment report =====
reportFile = fullfile(RESULT_ROOT, "experiment_report.txt");
fid = fopen(reportFile,'w');

fprintf(fid, "Speaker Recognition Experiment Report\n");
fprintf(fid, "====================================\n\n");

for i = 1:numExp
    fprintf(fid, "%2d mixtures → Accuracy: %.2f%%\n", ...
        mixtures(i), accuracies(i)*100);
end

[bestAcc, idx] = max(accuracies);

fprintf(fid, "\nBest performance: %d mixtures (%.2f%%)\n", ...
    mixtures(idx), bestAcc*100);

fprintf(fid, ...
"\nInterpretation:\nIncreasing model complexity improves performance up to an optimal point, after which overfitting degrades generalization.\n");

fclose(fid);

fprintf("Saved text report → %s\n", reportFile);

%% ===== Accuracy plot =====
figure;
plot(mixtures, accuracies*100, '-o','LineWidth',2);
xlabel("Number of Mixtures");
ylabel("Accuracy (%)");
title("Accuracy vs GMM Mixture Count");
grid on;

plotFile = fullfile(RESULT_ROOT, "accuracy_plot.png");
saveas(gcf, plotFile);

fprintf("Saved accuracy plot → %s\n", plotFile);

% ================= SUMMARY =================
fprintf("\n===== Accuracy Summary =====\n");
for m = 1:numel(allResults)
    fprintf("%2d mixtures: %.2f%%\n", ...
        allResults(m).numMixtures, ...
        100*allResults(m).accuracy);
end


