#include "Bridge.h"
#include "llama.h"
#include <algorithm>
#include <vector>
#include <mutex>
#include <cstring>
struct Engine { llama_model *model; int threads; int context; };
void *ec_open(const char *path, int threads, int context) {
    static std::once_flag once;
    std::call_once(once, []{ llama_backend_init(); });
    auto p = llama_model_default_params();
    p.n_gpu_layers = 0;
    auto *m = llama_model_load_from_file(path, p);
    return m ? new Engine{m, threads, context} : nullptr;
}
void ec_close(void *h) { if(h) { auto *e = static_cast<Engine*>(h); llama_model_free(e->model); delete e; } }
int ec_generate(void *h, const char *prompt, int max_tokens, void *user, int (*cb)(void *, const char *, int)) {
    if(!h || !prompt || !cb) return -1;
    auto *e = static_cast<Engine*>(h);
    auto *v = llama_model_get_vocab(e->model);
    auto cp = llama_context_default_params(); cp.n_ctx=e->context; cp.n_batch=256; cp.n_threads=e->threads; cp.n_threads_batch=e->threads;
    auto *ctx=llama_init_from_model(e->model, cp); if(!ctx) return -2;
    auto *sampler=llama_sampler_chain_init(llama_sampler_chain_default_params());
    llama_sampler_chain_add(sampler,llama_sampler_init_top_k(40));
    llama_sampler_chain_add(sampler,llama_sampler_init_temp(0.2f));
    llama_sampler_chain_add(sampler,llama_sampler_init_dist(LLAMA_DEFAULT_SEED));
    int result=0;
    int n=llama_tokenize(v,prompt,(int)strlen(prompt),nullptr,0,true,true);
    std::vector<llama_token> tokens(n<0?-n:n);
    n=llama_tokenize(v,prompt,(int)strlen(prompt),tokens.data(),(int)tokens.size(),true,true);
    if(n<=0 || n+max_tokens>e->context) result=-3;
    if(!result) {
        for(int i=0;i<n;i+=256) { if(!cb(user,nullptr,0)){result=1;break;} int count=std::min(256,n-i); if(llama_decode(ctx,llama_batch_get_one(tokens.data()+i,count))!=0){result=-4;break;} }
        for(int i=0;!result && i<max_tokens;i++) {
            auto token=llama_sampler_sample(sampler,ctx,-1);
            if(llama_vocab_is_eog(v,token)) break;
            char buf[256]; int len=llama_token_to_piece(v,token,buf,sizeof(buf),0,false);
            if(len<0){result=-5;break;}
            if(!cb(user,buf,len)){result=1;break;}
            if(llama_decode(ctx,llama_batch_get_one(&token,1))!=0){result=-4;break;}
        }
    }
    llama_sampler_free(sampler); llama_free(ctx); return result;
}
