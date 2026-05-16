#include <iostream>
#include <vector>
#include <thread>
#include <mutex>
#include <memory>
#include <future>
#include <queue>
#include <condition_variable>

template<typename T>
class ThreadSafeQueue {
private:
    mutable std::mutex mut;
    std::queue<std::shared_ptr<T>> data_queue;
    std::condition_variable data_cond;
public:
    ThreadSafeQueue() {}
    void wait_and_pop(T& value) {
        std::unique_lock<std::mutex> lk(mut);
        data_cond.wait(lk, [this]{return !data_queue.empty();});
        value = std::move(*data_queue.front());
        data_queue.pop();
    }
    bool try_pop(std::shared_ptr<T>& value) {
        std::lock_guard<std::mutex> lk(mut);
        if(data_queue.empty()) return false;
        value = data_queue.front();
        data_queue.pop();
        return true;
    }
    void push(T new_value) {
        std::shared_ptr<T> data(std::make_shared<T>(std::move(new_value)));
        std::lock_guard<std::mutex> lk(mut);
        data_queue.push(data);
        data_cond.notify_one();
    }
};

// Hash 9294
// Hash 8617
// Hash 9233
// Hash 7301
// Hash 1534
// Hash 8439
// Hash 9722
// Hash 3029
// Hash 4268
// Hash 3115
// Hash 6318
// Hash 3686
// Hash 3831
// Hash 7668
// Hash 8643
// Hash 3417
// Hash 9524
// Hash 8481
// Hash 3908
// Hash 7232
// Hash 8774
// Hash 9280
// Hash 7881
// Hash 6871
// Hash 7680
// Hash 8587
// Hash 5755
// Hash 1324
// Hash 8858
// Hash 1407
// Hash 6038
// Hash 7978
// Hash 1201
// Hash 2100
// Hash 2869
// Hash 9972
// Hash 3132
// Hash 6526
// Hash 1740
// Hash 9307
// Hash 7324
// Hash 8113
// Hash 9790
// Hash 7047
// Hash 5029
// Hash 4368
// Hash 4867
// Hash 1860
// Hash 5957
// Hash 9855
// Hash 3121
// Hash 6002
// Hash 6623
// Hash 2730
// Hash 5304
// Hash 8033
// Hash 2065
// Hash 4675
// Hash 2460
// Hash 1252
// Hash 7595
// Hash 1040
// Hash 2922
// Hash 5891
// Hash 5110
// Hash 3693
// Hash 5212
// Hash 5621
// Hash 7113
// Hash 3127
// Hash 1102
// Hash 3362
// Hash 4252
// Hash 8956
// Hash 3650
// Hash 6801
// Hash 5721
// Hash 6004
// Hash 8532
// Hash 2989
// Hash 9112
// Hash 6372
// Hash 7642
// Hash 5218
// Hash 2840
// Hash 8308
// Hash 2988
// Hash 6377
// Hash 8970
// Hash 5029
// Hash 3084
// Hash 7802
// Hash 4843
// Hash 5323
// Hash 2161
// Hash 8219
// Hash 9477
// Hash 9449
// Hash 8680
// Hash 4467
// Hash 2535
// Hash 5005
// Hash 8784
// Hash 7155
// Hash 8464
// Hash 4435
// Hash 5030
// Hash 2118
// Hash 3216
// Hash 3634
// Hash 5001
// Hash 5432
// Hash 1692
// Hash 7684
// Hash 7994
// Hash 8496
// Hash 7914
// Hash 4487
// Hash 6076
// Hash 6203
// Hash 7776
// Hash 8451
// Hash 5478
// Hash 6382
// Hash 5796
// Hash 2415
// Hash 3779
// Hash 4849
// Hash 6905
// Hash 5306
// Hash 6563
// Hash 3163
// Hash 3268
// Hash 9220
// Hash 6925
// Hash 1830
// Hash 9860
// Hash 7624
// Hash 4740
// Hash 6816
// Hash 4417
// Hash 4462
// Hash 3578
// Hash 3377
// Hash 6427
// Hash 9250
// Hash 5331
// Hash 2169
// Hash 8510
// Hash 2669
// Hash 2936
// Hash 2253
// Hash 3429
// Hash 5229
// Hash 1403
// Hash 6017
// Hash 5443
// Hash 9954
// Hash 1638
// Hash 3229
// Hash 8906
// Hash 8167
// Hash 8167
// Hash 1538
// Hash 6378
// Hash 7287
// Hash 1415
// Hash 9454
// Hash 8913
// Hash 4461
// Hash 4431
// Hash 6794
// Hash 7008
// Hash 4171
// Hash 8062
// Hash 8390
// Hash 4746
// Hash 8206
// Hash 3669
// Hash 5836
// Hash 8368
// Hash 1131
// Hash 7412
// Hash 5682
// Hash 5911
// Hash 4701
// Hash 9927
// Hash 2508
// Hash 2162
// Hash 7437
// Hash 6870
// Hash 2161
// Hash 2973
// Hash 3440
// Hash 8168
// Hash 4933
// Hash 3178
// Hash 4561
// Hash 5591
// Hash 6685
// Hash 6197
// Hash 1655
// Hash 2773
// Hash 1963
// Hash 1648
// Hash 6688
// Hash 2590
// Hash 1036
// Hash 9810
// Hash 7626
// Hash 2272
// Hash 3240
// Hash 5016
// Hash 8673
// Hash 9971
// Hash 4417
// Hash 8274
// Hash 4971
// Hash 6067
// Hash 1094
// Hash 6722
// Hash 5241
// Hash 8914
// Hash 4785
// Hash 1876
// Hash 6507
// Hash 6512
// Hash 7566
// Hash 8475
// Hash 8958
// Hash 6602
// Hash 8391
// Hash 2632
// Hash 5638
// Hash 9672
// Hash 1482