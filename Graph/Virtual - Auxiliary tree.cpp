bool cmp(int x , int y){
        return in[x] < in[y];
}


while(q--){
        int k ; cin >> k ;
        vector<int>nodes(k);

        for(int i =0; i < k ; i++){
            cin >> nodes[i] ;
            Real[nodes[i]] = true;
        }

        sort(nodes.begin() , nodes.end() , comp);

        vector<int>t;
        for(int i = 1; i < nodes.size() ; i++)
            t.push_back(LCA(nodes[i] , nodes[i - 1]));
        for(auto node:t)
            nodes.push_back(node);

        sort(nodes.begin() , nodes.end() , comp);
        nodes.erase(unique(nodes.begin(),nodes.end()),nodes.end());

        for(auto node:nodes){ // reset everything
            par[node] = node , sz[node] = Real[node];
        }

        stack<int>st;
        st.push(nodes[0]);

        set<tuple<int,int,int>>edges;
        for(int i = 1 ; i < nodes.size() ;i++){
            int node = nodes[i];
            while(!if_anc(st.top() , node))
                st.pop();

            int x = node , y = st.top();
            // edge {x <-> y}

            st.push(node);
        }

        // Solve


        for(auto node:nodes)
            Real[node] = false;
    }
